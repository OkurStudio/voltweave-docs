#include "MyAutoGenerator.h"

#include "Components/VWVBatteryComponent.h"
#include "Components/VWVSourceComponent.h"
#include "VWVAutomation.h"
#include "VWVFuelTankComponent.h"

AMyAutoGenerator::AMyAutoGenerator()
{
	bReplicates = true; // required for multiplayer: the actor has replicated Voltweave components

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Grid nodes are scene components. Their names are how other components refer to them.
	Generator = CreateDefaultSubobject<UVWVSourceComponent>(TEXT("Generator"));
	Generator->SetupAttachment(RootComponent);
	Generator->MaxOutputWatts = 3000.f;

	Battery = CreateDefaultSubobject<UVWVBatteryComponent>(TEXT("Battery"));
	Battery->SetupAttachment(RootComponent);
	Battery->InitialChargeFraction = 0.2f;

	Fuel = CreateDefaultSubobject<UVWVFuelTankComponent>(TEXT("Fuel"));
	Fuel->SourceName = TEXT("Generator");

	// Hysteresis: the sensor turns on above 80 % and off below 30 %. Inverted, "on" means "battery is low", so the generator runs.
	LowBatterySensor = CreateDefaultSubobject<UVWVThresholdSensorComponent>(TEXT("LowBatterySensor"));
	LowBatterySensor->Measure = EVWVMeasure::BatteryCharge;
	LowBatterySensor->OnAbove = 0.8f;
	LowBatterySensor->OffBelow = 0.3f;
	LowBatterySensor->bInvertOutput = true;

	FVWVComponentRef Target;
	Target.ComponentName = TEXT("Generator");
	LowBatterySensor->Targets.Add(Target);
}

void AMyAutoGenerator::BeginPlay()
{
	Super::BeginPlay();

	// Wiring the grid is a server job. The generator charges the battery over this connection.
	if (HasAuthority())
	{
		Generator->ConnectTo(Battery);
	}
}
