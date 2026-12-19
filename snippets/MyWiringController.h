#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyWiringController.generated.h"

class UVWVWiringComponent;
class UVWVInteractorComponent;
class UVWVBuilderComponent;

/** A player controller that can carry cables, use devices and place lamps. Bind the three functions to your input. */
UCLASS()
class MYGAME_API AMyWiringController : public APlayerController
{
	GENERATED_BODY()

public:
	AMyWiringController();

	virtual void Tick(float DeltaSeconds) override;

	/** Primary button: take a cable at a socket, add a bend in mid air, or plug the cable in. */
	UFUNCTION(BlueprintCallable, Category = "Voltweave")
	void PrimaryAction();

	/** Secondary button: undo the last bend, or drop the cable. */
	UFUNCTION(BlueprintCallable, Category = "Voltweave")
	void SecondaryAction();

	/** Use button: flip a switch, refuel a generator, repair a device. */
	UFUNCTION(BlueprintCallable, Category = "Voltweave")
	void UseAimedDevice();

	/** Build button: place a work lamp where the player is looking. */
	UFUNCTION(BlueprintCallable, Category = "Voltweave")
	void PlaceLamp();

protected:
	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVWiringComponent> Wiring;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVInteractorComponent> Interactor;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVBuilderComponent> Builder;

private:
	/** Eye location and view direction of the local player. */
	void GetAim(FVector& OutOrigin, FVector& OutDirection) const;
};
