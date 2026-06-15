// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Public/Struct/PuzzleData.h"
#include "PuzzleManager.generated.h"

class APuzzleBaseActor;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPuzzleComplete, FString, PuzzleName);

UCLASS()
class PUZZLE_API APuzzleManager : public AActor
{
	GENERATED_BODY()

public:
	APuzzleManager();
	UFUNCTION()
	void ProcessPuzzleLogic(FPuzzleData& Data);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* SFX_ButtonReset;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* SFX_ButtonOk;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* SFX_ButtonProceed;
protected:
	virtual void BeginPlay() override;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mesh")
	UStaticMeshComponent* MeshComponent;
public:
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	int CurrentStep = 0;
	
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	int TotalSteps;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	TArray<APuzzleBaseActor*> PuzzleObjects;
	
	int32 CurrentSequenceIndex = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	bool bCompleted;
	
	
	UPROPERTY(BlueprintAssignable, Category = "Puzzle|Events")
	FOnPuzzleComplete OnPuzzleComplete;
	
	void PlayDoneSound();
};
