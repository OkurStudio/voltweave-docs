#include "MyWiringController.h"

#include "Engine/World.h"
#include "VWVBuilderComponent.h"
#include "VWVDevices.h"
#include "VWVInteraction.h"
#include "VWVSocketComponent.h"
#include "VWVWiringComponent.h"

AMyWiringController::AMyWiringController()
{
	PrimaryActorTick.bCanEverTick = true;

	// The components live on the PlayerController, which the owning client's connection owns. That is what lets their server
	// functions reach the server.
	Wiring = CreateDefaultSubobject<UVWVWiringComponent>(TEXT("Wiring"));
	Interactor = CreateDefaultSubobject<UVWVInteractorComponent>(TEXT("Interactor"));
	Builder = CreateDefaultSubobject<UVWVBuilderComponent>(TEXT("Builder"));

	// The server refuses every class that is not on this list.
	Builder->AllowedClasses.Add(AVWVWorkLamp::StaticClass());
}

void AMyWiringController::GetAim(FVector& OutOrigin, FVector& OutDirection) const
{
	FRotator ViewRotation;
	GetPlayerViewPoint(OutOrigin, ViewRotation);
	OutDirection = ViewRotation.Vector();
}

void AMyWiringController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// The preview is a local, unreplicated drawing of the cable the player carries. Update it every frame.
	if (IsLocalController() && Wiring->IsWiring())
	{
		FVector Origin, Direction;
		GetAim(Origin, Direction);
		Wiring->UpdatePreview(Origin + Direction * 150.f, Wiring->FindTargetSocket(Origin, Direction));
	}
}

void AMyWiringController::PrimaryAction()
{
	FVector Origin, Direction;
	GetAim(Origin, Direction);
	UVWVSocketComponent* Socket = Wiring->FindTargetSocket(Origin, Direction);

	if (!Wiring->IsWiring())
	{
		if (Socket)
		{
			Wiring->BeginWiring(Socket);
		}
		return;
	}

	if (Socket)
	{
		Wiring->CommitWiring(Socket);
		return;
	}

	// Nothing to plug into: bend the cable around whatever the player is looking at.
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Origin, Origin + Direction * Wiring->WaypointDistanceCm, ECC_Visibility))
	{
		Wiring->AddWaypoint(Hit.ImpactPoint + Hit.ImpactNormal * 5.f);
	}
}

void AMyWiringController::SecondaryAction()
{
	if (!Wiring->IsWiring())
	{
		return;
	}
	if (Wiring->GetSession().Waypoints.Num() > 0)
	{
		Wiring->RemoveLastWaypoint();
	}
	else
	{
		Wiring->CancelWiring();
	}
}

void AMyWiringController::UseAimedDevice()
{
	FVector Origin, Direction;
	GetAim(Origin, Direction);
	if (UVWVInteractableComponent* Interactable = Interactor->FindInteractable(Origin, Direction))
	{
		Interactor->Interact(Interactable);
	}
}

void AMyWiringController::PlaceLamp()
{
	FVector Origin, Direction;
	GetAim(Origin, Direction);

	FTransform Placement;
	if (Builder->GetPlacementTransform(Origin, Direction, 0.f, Placement))
	{
		Builder->PlaceDevice(AVWVWorkLamp::StaticClass(), Placement);
	}
}
