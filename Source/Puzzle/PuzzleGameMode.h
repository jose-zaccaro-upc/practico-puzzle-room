// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Public/Actor/PuzzleManager.h"
#include "PuzzleGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPuzzlseCompleted);

UCLASS(abstract)
class APuzzleGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APuzzleGameMode();
	
protected:
	virtual void BeginPlay() override;
	
public:
	UFUNCTION()
	void CompletePuzzle(FString PuzzleName);		
	
	UPROPERTY(BlueprintAssignable, Category = "Puzzle|Events")
	FOnPuzzlseCompleted OnGameEnd;	
	
	UPROPERTY()
	TArray<AActor*> FoundManagers;
	
	UPROPERTY()
	TArray<FString> CompletedPuzzles;
};



