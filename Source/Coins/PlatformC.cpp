// Fill out your copyright notice in the Description page of Project Settings.


#include "PlatformC.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"


// Sets default values
APlatformC::APlatformC()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Mesh"));
	PlatformMesh->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);

	MovementDirection = FVector(0.0f, 0.0f, 1.0f);
	
	Speed = 100.0f;

	//
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Collision Mesh"));
	
	
}

// Called when the game starts or when spawned
void APlatformC::BeginPlay()
{
	Super::BeginPlay();
	
	InitialPosition = GetActorLocation();
	LocalSpeed = Speed;
	CurrentLocation = InitialPosition;
	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &APlatformC::OnPlataformBeginOverlap);
	BoxCollision->OnComponentEndOverlap.AddDynamic(this, &APlatformC::OnPlataformEndOverlap);

}

void APlatformC::OnPlataformBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherComp)
	{
		//el jugador viene de otherActor, tenemos que hacer un cast para obtenerlo...
		// o sea el resultado de castear OtherActor a ACharacter lo guardo en PlayerCharacter
		if (ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor))
		{
			Speed = 0;
			GEngine->AddOnScreenDebugMessage(-1, 0.9f, FColor::Red, TEXT("Bien"));

		}
	}
}

void APlatformC::OnPlataformEndOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	Speed = LocalSpeed;
}

// Called every frame
void APlatformC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentLocation += MovementDirection * Speed * DeltaTime;

	SetActorLocation(CurrentLocation);

	float CurrentDistance =  FVector::Dist(InitialPosition, 
	CurrentLocation);
	if (CurrentDistance >= MaximumDistance)
	{
		InitialPosition = CurrentLocation;
		MovementDirection *= -1;
		
	}
}

