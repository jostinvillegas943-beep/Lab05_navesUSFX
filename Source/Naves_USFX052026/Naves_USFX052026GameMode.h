#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Naves_USFX052026GameMode.generated.h"

UCLASS()
class NAVES_USFX052026_API ANaves_USFX052026GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANaves_USFX052026GameMode();

protected:
	virtual void BeginPlay() override;
};