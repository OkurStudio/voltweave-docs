#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyPumpStation.generated.h"

class UVWVConsumerComponent;
class UVWVFaultComponent;
class UVWVSocketComponent;
class UVWVInteractableComponent;

/** A complete custom device: it takes power through a socket, has a switch to use and breaks when it is damaged. */
UCLASS()
class MYGAME_API AMyPumpStation : public AActor
{
	GENERATED_BODY()

public:
	AMyPumpStation();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVConsumerComponent> Motor;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVFaultComponent> Fault;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVSocketComponent> PowerInlet;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVInteractableComponent> Switch;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVInteractableComponent> Service;
};
