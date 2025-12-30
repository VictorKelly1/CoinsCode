// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinClasssC.h"
#include "Kismet/GameplayStatics.h"

//include de clases propias
#include "CoinsGM.h"

// Sets default values
ACoinClasssC::ACoinClasssC()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	/*Crea un componente de malla estática (UStaticMeshComponent) llamado "Coin Mesh Component"
	 *y lo asigna al puntero CoinMesh. Este componente representa la malla 3D de la moneda en tu
	 *actor (por ejemplo, para verla y colisionar con ella).*/
	CoinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Coin Mesh Component"));
	// adjuntando un componente (CoinMesh) a otro componente, normalmente el componente raíz del actor.
	CoinMesh->SetupAttachment(GetRootComponent());

	//establece las medidas de la malla asignada, solo es recomendado setear desde el codigo cuando se nesesite acceder a los valores aqui 
	//CoinMesh->SetRelativeLocation(FVector(0.6, 0.6, 0.6));
	//CoinMesh->AddWorldRotation(FRotator(90.f, 0.0f, 0.0f));

	//cada vez que hay un overlap(colicion o posiscionamiento) llama la funcion 
	CoinMesh->OnComponentBeginOverlap.AddDynamic(this, &ACoinClasssC::CoinMeshBeginOverlap);
}

// Called when the game starts or when spawned
void ACoinClasssC::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACoinClasssC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


void ACoinClasssC::CoinMeshBeginOverlap(UPrimitiveComponent* OverlappedComeponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Has recolectado una moneda!"));
	}

	//llamar al metodo de contar monedas de la clase CoinsGM
	//obtengo el mundo en un puntero para poder acceder a sus caracteristicas
	UWorld* World = GetWorld();
	if (World != nullptr)
	{
		//ahora lo mismo con GameModeRef, Obtiene el modo de juego de world en una variable GameModeBase
		AGameModeBase*  GameModeRef = UGameplayStatics::GetGameMode(World);

		if (GameModeRef)
		{
			//obtengo la referencia y casteo de GameModeRef,  y tengo todo de CoinsGM
			ACoinsGM* CastedGameMode = Cast<ACoinsGM>(GameModeRef);
			if (CastedGameMode)
			{
				CastedGameMode->CoinsCounterC();
			}
		}
		
	}
	Destroy();
}
