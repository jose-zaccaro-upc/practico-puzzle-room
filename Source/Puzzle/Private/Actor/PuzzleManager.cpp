// Fill out your copyright notice in the Description page of Project Settings.

#include "Public/Actor/PuzzleBaseActor.h"
#include "Public/Actor/PuzzleManager.h"

#include "Kismet/GameplayStatics.h"


APuzzleManager::APuzzleManager()
{
	PrimaryActorTick.bCanEverTick = true;
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    
	RootComponent = MeshComponent;
}

void APuzzleManager::BeginPlay()
{
	Super::BeginPlay();
	if (PuzzleObjects.Num() == 0)
	{
		return;
	}
	for (APuzzleBaseActor* Actor : PuzzleObjects)
	{
		Actor->PuzzleManager = this;
	}
}

void APuzzleManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APuzzleManager::ProcessPuzzleLogic(FPuzzleData& Data) {
	if (Data.StageType == EPuzzleStage::SequenceButton && !bCompleted) {
		if (Data.SequenceOrder == CurrentSequenceIndex) {
			CurrentSequenceIndex++;
			if (SFX_ButtonProceed)
			{
				UGameplayStatics::PlaySound2D(GetWorld(), SFX_ButtonProceed);
			}
			if (CurrentSequenceIndex > PuzzleObjects.Num()) {
				bCompleted = true;
				if (SFX_ButtonOk)
				{
					FTimerHandle SoundTimerHandle;
					GetWorld()->GetTimerManager().SetTimer(
						SoundTimerHandle, 
						this, 
						&APuzzleManager::PlayDoneSound, 
						1.5f, 
						false
					);
				}
				OnPuzzleComplete.Broadcast("SequenceButtons");
			}
		} else {
			CurrentSequenceIndex = 1;
			if (SFX_ButtonReset)
			{
				UGameplayStatics::PlaySound2D(GetWorld(), SFX_ButtonReset);
			}
			for (APuzzleBaseActor* PuzzleObject : PuzzleObjects) 
			{
				PuzzleObject->HandleReset(IInteractableInterface::Execute_GetPuzzleData(PuzzleObject).ObjectId);
			}
		}
		return;
	}

	if (Data.StageType == EPuzzleStage::ObjectInsertion && !bCompleted) {
		if (SFX_ButtonOk)
		{
			FTimerHandle SoundTimerHandle;
			GetWorld()->GetTimerManager().SetTimer(
				SoundTimerHandle, 
				this, 
				&APuzzleManager::PlayDoneSound, 
				1.5f, 
				false
			);
		}
		bCompleted = true;
		OnPuzzleComplete.Broadcast("ObjectInsertion");
		return;
	}

	if (Data.StageType == EPuzzleStage::PasswordPad && !bCompleted) {
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				5.0f,
				FColor::Green,
				FString::Printf(TEXT("EJECUTO PASS OK"))
			);
		}
		if (SFX_ButtonOk)
		{
			FTimerHandle SoundTimerHandle;
			GetWorld()->GetTimerManager().SetTimer(
				SoundTimerHandle, 
				this, 
				&APuzzleManager::PlayDoneSound, 
				.5f, 
				false
			);
		}
		bCompleted = true;
		OnPuzzleComplete.Broadcast("PasswordPad");
	}
}

void APuzzleManager::PlayDoneSound()
{
	UGameplayStatics::PlaySound2D(GetWorld(), SFX_ButtonOk);
}