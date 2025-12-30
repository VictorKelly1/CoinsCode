// Fill out your copyright notice in the Description page of Project Settings.


#include "DeadCheckerC.h"
#include <Components/BoxComponent.h>

#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ADeadCheckerC::ADeadCheckerC()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(FName("BoxCollision"));
	RootComponent = BoxCollision;

	BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ADeadCheckerC::DeadTriggerOverlapp);
}

// Called when the game starts or when spawned
void ADeadCheckerC::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADeadCheckerC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADeadCheckerC::DeadTriggerOverlapp(UPrimitiveComponent* OverlapComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AActor* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (OtherActor && OtherActor == PlayerCharacter && TargetActor)
	{
		if (GEngine)
		{
			PlayerCharacter->SetActorLocation(TargetActor->GetActorLocation());
		}
	}
	
}