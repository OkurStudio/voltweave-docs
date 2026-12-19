#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "VWVEnvironmentSource.h"
#include "MyWeatherState.generated.h"

/** A game state that feeds your own sun and wind into Voltweave's solar panels and wind turbines. */
UCLASS()
class MYGAME_API AMyWeatherState : public AGameStateBase, public IVWVEnvironmentProvider
{
	GENERATED_BODY()

public:
	/** 0 is night, 1 is high noon. Drive it from your day and night system. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	float Daylight = 1.f;

	/** 0 is calm, 1 is a storm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weather")
	float WindStrength = 0.5f;

	virtual float GetEnvironmentFactor_Implementation(EVWVEnvironmentKind Kind) const override;
};
