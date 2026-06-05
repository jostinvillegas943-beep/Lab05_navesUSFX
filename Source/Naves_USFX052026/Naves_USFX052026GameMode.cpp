#include "Naves_USFX052026GameMode.h"
#include "LaberintoFacade.h"
#include "Engine/World.h"

ANaves_USFX052026GameMode::ANaves_USFX052026GameMode()
{
}

void ANaves_USFX052026GameMode::BeginPlay()
{
	Super::BeginPlay();

	// Invocamos la Fachada. Ella se encargará de instanciar la matriz y los actores.
	ALaberintoFacade* LaberintoFacade = GetWorld()->SpawnActor<ALaberintoFacade>(ALaberintoFacade::StaticClass());

	if (LaberintoFacade)
	{
		LaberintoFacade->GenerarLaberintoYEnemigos();
	}
}