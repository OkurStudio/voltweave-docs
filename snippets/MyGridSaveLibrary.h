#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MyGridSaveLibrary.generated.h"

/** Quick save and quick load of the electrical state of the level. Call both on the server (or in single player). */
UCLASS()
class MYGAME_API UMyGridSaveLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Voltweave", meta = (WorldContext = "WorldContextObject"))
	static bool QuickSave(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "Voltweave", meta = (WorldContext = "WorldContextObject"))
	static bool QuickLoad(const UObject* WorldContextObject);
};
