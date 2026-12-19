#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MyWireTools.generated.h"

class AVWVWireActor;
class UVWVSocketComponent;

/** Wires made from server code: scripted levels, AI, sabotage. Players use the wiring component instead. */
UCLASS()
class MYGAME_API UMyWireTools : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Connects two sockets. Returns null (and logs the reason) if the wire is refused. Server only. */
	static AVWVWireActor* ConnectSockets(const UObject* WorldContextObject, UVWVSocketComponent* SocketA, UVWVSocketComponent* SocketB);

	/** Cuts every wire plugged into a socket. Server only. */
	static void CutAllWires(UVWVSocketComponent* Socket);
};
