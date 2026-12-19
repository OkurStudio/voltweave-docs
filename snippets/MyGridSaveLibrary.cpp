#include "MyGridSaveLibrary.h"

#include "VWVPersistence.h"

bool UMyGridSaveLibrary::QuickSave(const UObject* WorldContextObject)
{
	const UVWVSaveSubsystem* Saves = UVWVSaveSubsystem::Get(WorldContextObject);
	return Saves && Saves->SaveToSlot(TEXT("QuickSave"));
}

bool UMyGridSaveLibrary::QuickLoad(const UObject* WorldContextObject)
{
	UVWVSaveSubsystem* Saves = UVWVSaveSubsystem::Get(WorldContextObject);
	if (!Saves)
	{
		return false;
	}

	const FVWVRestoreReport Report = Saves->LoadFromSlot(TEXT("QuickSave"));
	for (const FString& Warning : Report.Warnings)
	{
		UE_LOG(LogTemp, Warning, TEXT("Voltweave load: %s"), *Warning);
	}
	return Report.bSuccess;
}
