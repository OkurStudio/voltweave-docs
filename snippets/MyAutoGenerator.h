#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyAutoGenerator.generated.h"

class UVWVSourceComponent;
class UVWVBatteryComponent;
class UVWVFuelTankComponent;
class UVWVThresholdSensorComponent;

/** A generator that charges a battery and starts itself when the battery runs low, without any Blueprint or tick code. */
UCLASS()
class MYGAME_API AMyAutoGenerator : public AActor
{
	GENERATED_BODY()

public:
	AMyAutoGenerator();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVSourceComponent> Generator;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVBatteryComponent> Battery;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVFuelTankComponent> Fuel;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVThresholdSensorComponent> LowBatterySensor;
};
