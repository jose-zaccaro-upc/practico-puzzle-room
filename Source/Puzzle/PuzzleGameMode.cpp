
#include "PuzzleGameMode.h"

#include "Kismet/GameplayStatics.h"

APuzzleGameMode::APuzzleGameMode()
{
}

void APuzzleGameMode::BeginPlay()
{
	Super::BeginPlay();
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APuzzleManager::StaticClass(), FoundManagers);
	for (AActor* Actor : FoundManagers)
	{
		APuzzleManager* PuzzleManager = Cast<APuzzleManager>(Actor);
		if (PuzzleManager)
		{
			PuzzleManager->OnPuzzleComplete.AddDynamic(this, &APuzzleGameMode::CompletePuzzle);
		}
	}
}

void APuzzleGameMode::CompletePuzzle(FString PuzzleName)
{
	CompletedPuzzles.Add(PuzzleName);
	GEngine->AddOnScreenDebugMessage(
	-1,
	5.0f,
	FColor::Green,
	FString::Printf(TEXT("Se agregó al codice el puzzle: %s"), *PuzzleName)
);
	if (CompletedPuzzles.Num() == FoundManagers.Num())
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-2,
				5.0f,
				FColor::Green,
				FString::Printf(TEXT("Felicidades! Finalizaste los puzzles!!"))
			);
		}
		OnGameEnd.Broadcast();
	}
}
