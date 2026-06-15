#pragma once
#include "CoreMinimal.h"
#include "PuzzleData.generated.h"

UENUM(BlueprintType)
enum class EPuzzleStage : uint8 {
	SequenceButton,
	ObjectInsertion,
	PasswordPad
};

USTRUCT(BlueprintType)
struct FPuzzleData {
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FName ObjectId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	EPuzzleStage StageType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	int32 SequenceOrder = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	FString TargetPassword;

	UPROPERTY(BlueprintReadWrite, Category = "Puzzle")
	bool bIsUsed = false;
};