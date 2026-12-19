#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "VWVWireInventory.h"
#include "MyWirePlayerState.generated.h"

/** Gives every player a limited amount of cable. The wiring component spends and refunds it on the server. */
UCLASS()
class MYGAME_API AMyWirePlayerState : public APlayerState, public IVWVWireInventory
{
	GENERATED_BODY()

public:
	/** Cable the player owns, in centimeters. Only the server changes it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wire")
	float WireCm = 3000.f;

	//~ Begin IVWVWireInventory
	virtual float GetAvailableWireLength_Implementation(const UVWVWireStyle* Style) const override;
	virtual bool SpendWireLength_Implementation(const UVWVWireStyle* Style, float LengthCm) override;
	virtual void RefundWireLength_Implementation(const UVWVWireStyle* Style, float LengthCm) override;
	//~ End IVWVWireInventory
};
