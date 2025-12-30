#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CoinsGM.generated.h"

UCLASS()
class COINS_API ACoinsGM : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	//Function declaration
	ACoinsGM();
	
	FTimerHandle CountdownTimerHandle;

	//
	UFUNCTION(BlueprintCallable)
	void CallTimerUpdate();
	//
	void CountdownTick();
	//Create function being play 
	virtual void BeginPlay() override;
	//Create a function tick 
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	int32 TimeRemaining = 30;

	
	//
	int32 DisplayKey = -1;
	float DisplayTime = 5.0f;
	FColor DisplayColor = FColor::White;
	FString DisplayMessage = FString::Printf(TEXT("The memory value of this object is: %d"), sizeof(ACoinsGM));

	//variables de logica de victoria
	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	int32 CoinsGatheredC = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	int32 CoinsNeededC = 5;

	UFUNCTION(BlueprintCallable)
	void CoinsCounterC();

	UFUNCTION()
	void WinningConditionCheck();

	UFUNCTION(BlueprintCallable)
	void FadeOutSong(float FadeOutValue);

	UPROPERTY(EditAnywhere, Category = "Sound")
	float FadeOutTime = 0.5;

	//variable para contar la cantidad de objetos de la clase coin
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 CoinsFound;

	UFUNCTION()//accede a todos los objetos de una clase
	void GetAllCoinsInWorld(TSubclassOf<AActor> ActorClass);

	//para evitar el movimiento al ganar
	UFUNCTION()
	void DisablePlayerInput(APawn* Player);
	
protected: 
	UPROPERTY(EditAnywhere, Category = "Sound")
	USoundBase* MusicSound;

	UPROPERTY(EditAnywhere, Category = "Sound")
	UAudioComponent* MusicAudioComponent;
};
