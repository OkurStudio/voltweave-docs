#include "MyWirePlayerState.h"

float AMyWirePlayerState::GetAvailableWireLength_Implementation(const UVWVWireStyle* Style) const
{
	return WireCm;
}

bool AMyWirePlayerState::SpendWireLength_Implementation(const UVWVWireStyle* Style, float LengthCm)
{
	if (LengthCm > WireCm)
	{
		return false; // refusing means the cable is not built
	}
	WireCm -= LengthCm;
	return true;
}

void AMyWirePlayerState::RefundWireLength_Implementation(const UVWVWireStyle* Style, float LengthCm)
{
	WireCm += LengthCm;
}
