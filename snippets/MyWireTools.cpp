#include "MyWireTools.h"

#include "VWVSocketComponent.h"
#include "VWVWireActor.h"

AVWVWireActor* UMyWireTools::ConnectSockets(const UObject* WorldContextObject, UVWVSocketComponent* SocketA, UVWVSocketComponent* SocketB)
{
	EVWVWireResult Result = EVWVWireResult::Ok;

	// No waypoints: the wire hangs between the plugs. No style: the defaults. BuildWire checks compatibility and capacity,
	// but not reach or obstruction, because no player is involved.
	AVWVWireActor* Wire = AVWVWireActor::BuildWire(WorldContextObject, SocketA, SocketB, {}, nullptr, Result);
	if (!Wire)
	{
		UE_LOG(LogTemp, Warning, TEXT("Wire refused: %s"), *UEnum::GetValueAsString(Result));
	}
	return Wire;
}

void UMyWireTools::CutAllWires(UVWVSocketComponent* Socket)
{
	if (!Socket)
	{
		return;
	}
	for (AVWVWireActor* Wire : Socket->GetWires())
	{
		Wire->Sever();
	}
}
