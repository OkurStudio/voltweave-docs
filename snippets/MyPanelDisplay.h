#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VWVPanelComponent.h"
#include "MyPanelDisplay.generated.h"

class UTextRenderComponent;
class UVWVConsumerComponent;

/** A wall screen that needs 20 W and shows the supply and demand of the network it is plugged into. It works on the server and on every client. */
UCLASS()
class MYGAME_API AMyPanelDisplay : public AActor
{
	GENERATED_BODY()

public:
	AMyPanelDisplay();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandlePanelUpdated(const FVWVPanelData& Data);

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVConsumerComponent> ScreenPower;

	UPROPERTY(VisibleAnywhere, Category = "Voltweave")
	TObjectPtr<UVWVPanelComponent> Panel;

	UPROPERTY(VisibleAnywhere, Category = "Display")
	TObjectPtr<UTextRenderComponent> Text;
};
