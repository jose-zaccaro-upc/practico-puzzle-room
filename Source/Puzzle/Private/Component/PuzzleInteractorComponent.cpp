#include "Public/Component/PuzzleInteractorComponent.h"
#include "Public/Interface/InteractableInterface.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"

UPuzzleInteractorComponent::UPuzzleInteractorComponent() {
    PrimaryComponentTick.bCanEverTick = false;
}

void UPuzzleInteractorComponent::PerformInteractionTrace() {
    APawn* OwnerPawn = Cast<APawn>(GetOwner());
    if (!OwnerPawn) return;

    APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
    if (!PC || !PC->PlayerCameraManager) return;

    FVector StartTrace = PC->PlayerCameraManager->GetCameraLocation();
    FVector CameraForward = PC->PlayerCameraManager->GetCameraRotation().Vector();
    FVector EndTrace = StartTrace + (CameraForward * TraceDistance);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(OwnerPawn);

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult, 
        StartTrace, 
        EndTrace, 
        ECC_Visibility, 
        QueryParams
    );

    if (bHit && HitResult.GetActor()) {
        AActor* HitActor = HitResult.GetActor();
        if (HitActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()) && IInteractableInterface::Execute_CanInteract(HitActor)) {
            FPuzzleData Data = IInteractableInterface::Execute_GetPuzzleData(HitActor);
            
            OnObjectScanned.Broadcast(Data.ObjectId);
            IInteractableInterface::Execute_Interact(HitActor, OwnerPawn);
        }
    }
}

