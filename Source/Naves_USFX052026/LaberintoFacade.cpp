// Fill out your copyright notice in the Description page of Project Settings.
#include "LaberintoFacade.h"
#include "Bloque.h"
#include "Enemigo.h"
#include "Engine/World.h"

ALaberintoFacade::ALaberintoFacade()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ALaberintoFacade::GenerarLaberintoYEnemigos()
{
	// MATRIZ DE 13x13 recuperada de tu diseño original
	int32 DisenoLaberinto[13][13] = {
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1},
		{1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
		{0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1},
		{1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1},
		{1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
		{1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
		{1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	};

	const float Espaciado = 100.0f;

	// 1. Cargar las posiciones en la estructura TLista
	for (int32 Fila = 0; Fila < 13; Fila++)
	{
		for (int32 Col = 0; Col < 13; Col++)
		{
			if (DisenoLaberinto[Fila][Col] == 1)
			{
				float PosX = (Fila - 6) * Espaciado;
				float PosY = (Col - 6) * Espaciado;

				ListaBloques.Agregar(FVector(PosX, PosY, 100.0f));
			}
		}
	}

	// 2. Procesar la TLista para instanciar los bloques en el mundo
	Nodo<FVector>* Actual = ListaBloques.Cabeza;
	int32 ID = 0;

	while (Actual)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Name = FName(*FString::Printf(TEXT("MuroPegado_%d"), ID));
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ABloque* NuevoBloque = GetWorld()->SpawnActor<ABloque>(
			ABloque::StaticClass(),
			Actual->Dato,
			FRotator::ZeroRotator,
			SpawnParams
		);

		if (NuevoBloque)
		{
			NuevoBloque->SetActorScale3D(FVector(1.0f, 1.0f, 3.0f));
			ID++;
		}

		Actual = Actual->Siguiente;
	}

	// 3. Instanciación del Enemigo en el centro libre (0,0,150)
	FActorSpawnParameters EnemyParams;
	EnemyParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	GetWorld()->SpawnActor<AEnemigo>(
		AEnemigo::StaticClass(),
		FVector(0.0f, 0.0f, 150.0f),
		FRotator::ZeroRotator,
		EnemyParams
	);
}