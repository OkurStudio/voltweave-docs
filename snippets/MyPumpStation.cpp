#include "MyPumpStation.h"

#include "Components/StaticMeshComponent.h"
#include "Components/VWVConsumerComponent.h"
#include "VWVFaultComponent.h"
#include "VWVInteraction.h"
#include "VWVSocketComponent.h"

AMyPumpStation::AMyPumpStation()
{
	bReplicates = true;

	UStaticMeshComponent* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	RootComponent = Body;

	// 1. The electrical part: a 400 W consumer.
	Motor = CreateDefaultSubobject<UVWVConsumerComponent>(TEXT("Motor"));
	Motor->SetupAttachment(Body);
	Motor->RequestedWatts = 400.f;

	// 2. A socket where players plug a cable in. NodeName is the name of the node component it feeds.
	PowerInlet = CreateDefaultSubobject<UVWVSocketComponent>(TEXT("PowerInlet"));
	PowerInlet->SetupAttachment(Body);
	PowerInlet->SetRelativeLocation(FVector(40.f, 0.f, 60.f));
	PowerInlet->NodeName = TEXT("Motor");
	PowerInlet->Direction = EVWVSocketDirection::Input;
	PowerInlet->DisplayName = FText::FromString(TEXT("Pump power"));

	// 3. A switch that players can use. The server applies it, so it works in multiplayer.
	Switch = CreateDefaultSubobject<UVWVInteractableComponent>(TEXT("Switch"));
	Switch->SetupAttachment(Body);
	Switch->SetRelativeLocation(FVector(40.f, 30.f, 90.f));
	Switch->Kind = EVWVInteractionKind::ToggleConsumer;
	Switch->TargetName = TEXT("Motor");
	Switch->DisplayName = FText::FromString(TEXT("Pump"));

	// 4. Health: below 25 % the motor stops conducting, and a repair interaction brings it back.
	Fault = CreateDefaultSubobject<UVWVFaultComponent>(TEXT("Fault"));
	Fault->NodeName = TEXT("Motor");
	Fault->Effect = EVWVFaultEffect::DisableDevice;

	Service = CreateDefaultSubobject<UVWVInteractableComponent>(TEXT("Service"));
	Service->SetupAttachment(Body);
	Service->SetRelativeLocation(FVector(40.f, -30.f, 90.f));
	Service->Kind = EVWVInteractionKind::Repair;
	Service->DisplayName = FText::FromString(TEXT("Pump"));
}
