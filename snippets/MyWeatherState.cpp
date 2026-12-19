#include "MyWeatherState.h"

float AMyWeatherState::GetEnvironmentFactor_Implementation(EVWVEnvironmentKind Kind) const
{
	switch (Kind)
	{
	case EVWVEnvironmentKind::Solar:
		return Daylight;
	case EVWVEnvironmentKind::Wind:
		return WindStrength;
	default:
		return -1.f; // a negative value lets the built-in model decide
	}
}
