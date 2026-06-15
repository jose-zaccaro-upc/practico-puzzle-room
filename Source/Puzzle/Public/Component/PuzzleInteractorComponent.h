#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Public/Struct/PuzzleData.h"
#include "PuzzleInteractorComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnObjectDetected, FName, ObjectId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPuzzleReset, FName, PuzzleId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPuzzleProgress, int32, CurrentStep, int32, TotalSteps);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PUZZLE_API UPuzzleInteractorComponent : public UActorComponent {
	GENERATED_BODY()

public:    
	UPuzzleInteractorComponent();

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void PerformInteractionTrace();

	UPROPERTY(BlueprintAssignable, Category = "Puzzle|Events")
	FOnObjectDetected OnObjectScanned;

	
	UPROPERTY(BlueprintAssignable, Category = "Puzzle|Events")
	FOnPuzzleReset OnPuzzleReset;

private:
	UPROPERTY(EditAnywhere, Category = "Puzzle|Settings")
	float TraceDistance = 300.f;

	UPROPERTY(VisibleAnywhere, Category = "Puzzle|Codex")
	TArray<FName> CompletedPuzzlesCodex;

};