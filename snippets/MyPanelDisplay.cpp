#include "MyPanelDisplay.h"

#include "Components/TextRenderComponent.h"
#include "Components/VWVConsumerComponent.h"

AMyPanelDisplay::AMyPanelDisplay()
{
	bReplicates = true;

	Text = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text"));
	RootComponent = Text;

	// The screen is a consumer, so it only works while it has power. The panel reads the network of the node it names.
	ScreenPower = CreateDefaultSubobject<UVWVConsumerComponent>(TEXT("Power"));
	ScreenPower->SetupAttachment(Text);
	ScreenPower->RequestedWatts = 20.f;

	Panel = CreateDefaultSubobject<UVWVPanelComponent>(TEXT("Panel"));
	Panel->NodeName = TEXT("Power");
}

void AMyPanelDisplay::BeginPlay()
{
	Super::BeginPlay();

	// The event fires on the server and on clients, and only when a reading changed.
	Panel->OnPanelUpdated.AddDynamic(this, &AMyPanelDisplay::HandlePanelUpdated);
	HandlePanelUpdated(Panel->GetData());
}

void AMyPanelDisplay::HandlePanelUpdated(const FVWVPanelData& Data)
{
	if (!Data.bValid)
	{
		Text->SetText(FText::FromString(TEXT("NO SIGNAL")));
		return;
	}

	Text->SetText(FText::FromString(FString::Printf(TEXT("%.0f W of %.0f W\n%s"),
		Data.DeliveredWatts, Data.SupplyWatts, Data.bOverloaded ? TEXT("OVERLOAD") : TEXT("OK"))));
}
