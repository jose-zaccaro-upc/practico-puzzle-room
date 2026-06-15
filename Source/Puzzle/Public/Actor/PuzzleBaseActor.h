#pragma once
#include "CoreMinimal.h"
#include "PuzzleManager.h"
#include "GameFramework/Actor.h"
#include "Public/Interface/InteractableInterface.h"
#include "PuzzleBaseActor.generated.h"


UCLASS()
class PUZZLE_API APuzzleBaseActor : public AActor, public IInteractableInterface {
	GENERATED_BODY()
    
public:    
	APuzzleBaseActor();
	virtual void BeginPlay() override;
	UFUNCTION()
	void HandleReset(FName PuzzleId);
			
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle Data")
	APuzzleManager* PuzzleManager;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle Data")
	bool CanInteract = true;
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mesh")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle Data")
	FPuzzleData ObjectData;

	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FPuzzleData GetPuzzleData_Implementation() const override { return ObjectData; }
	virtual bool CanInteract_Implementation() const override { return CanInteract; };
};