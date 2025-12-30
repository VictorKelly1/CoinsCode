// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DeadCheckerC.generated.h"

UCLASS()
class COINS_API ADeadCheckerC : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADeadCheckerC();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* TargetActor;

	//una forma de obtener la clase sin include en el header
	//pero si va en el .cpp
	UPROPERTY()
	class UBoxComponent* BoxCollision;

	UFUNCTION()
	void DeadTriggerOverlapp(UPrimitiveComponent* OverlapComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
