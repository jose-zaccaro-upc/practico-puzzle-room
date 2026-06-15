#include "Public/Actor/PuzzleBaseActor.h"

#include "PuzzleCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Public/Component/PuzzleInteractorComponent.h"

APuzzleBaseActor::APuzzleBaseActor()
{
	PrimaryActorTick.bCanEverTick = false;
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	RootComponent = MeshComponent;
}

void APuzzleBaseActor::BeginPlay()
{
	Super::BeginPlay();
}

void APuzzleBaseActor::Interact_Implementation(AActor* Interactor) {
	if (ObjectData.bIsUsed) return;
	ObjectData.bIsUsed = true;
	FPuzzleData Data = Execute_GetPuzzleData(this);
	PuzzleManager->ProcessPuzzleLogic(Data);
}

void APuzzleBaseActor::HandleReset(const FName PuzzleId)
{
	if (PuzzleId != ObjectData.ObjectId || !ObjectData.bIsUsed) return;
	ObjectData.bIsUsed = false;
}

