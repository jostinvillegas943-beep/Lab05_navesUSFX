#include "Enemigo.h"
#include "Bloque.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"

AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	MallaEnemigo->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	MallaEnemigo->SetCollisionResponseToAllChannels(ECR_Block);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> EsferaAsset(
		TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'")
	);

	if (EsferaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(EsferaAsset.Object);
	}

	Velocidad = 450.0f;
	DireccionMovimiento = FVector(1.0f, 0.6f, 0.0f).GetSafeNormal();

	RebotesTotales = 0;
	LimiteRebotes = 50;
}

void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	SpawnLocation = GetActorLocation();
}

void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime); // Mantenemos la corrección del Super::Tick sin el doble Super

	FVector ActualLocation = GetActorLocation();
	float DistanciaFrame = Velocidad * DeltaTime;

	if (DireccionMovimiento.IsNearlyZero())
	{
		DireccionMovimiento = FVector(1.0f, 0.5f, 0.0f).GetSafeNormal();
	}

	FVector Direccion = DireccionMovimiento.GetSafeNormal();
	FVector FinTrace = ActualLocation + (Direccion * (DistanciaFrame + 55.0f));

	ActualLocation.Z = 150.0f;
	FinTrace.Z = 150.0f;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, ActualLocation, FinTrace, ECC_WorldStatic, Params))
	{
		if (Hit.GetActor() && Hit.GetActor()->IsA(ABloque::StaticClass()))
		{
			FVector Reflejado = Direccion.MirrorByVector(Hit.Normal);
			Reflejado.Z = 0.0f;

			float DesvioAleatorio = FMath::FRandRange(-20.0f, 20.0f);
			Reflejado = Reflejado.RotateAngleAxis(DesvioAleatorio, FVector(0.0f, 0.0f, 1.0f));

			DireccionMovimiento = Reflejado.GetSafeNormal();

			FVector PosicionCorregida = Hit.Location + (Hit.Normal * 56.0f);
			PosicionCorregida.Z = 150.0f;
			SetActorLocation(PosicionCorregida);

			RebotesTotales++;
			if (RebotesTotales >= LimiteRebotes)
			{
				SetActorLocation(SpawnLocation);
				RebotesTotales = 0;
			}
			return;
		}
	}

	FVector NuevaPosicion = ActualLocation + (DireccionMovimiento * DistanciaFrame);
	NuevaPosicion.Z = 150.0f;
	SetActorLocation(NuevaPosicion);
}