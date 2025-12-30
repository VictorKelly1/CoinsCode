// Fill out your copyright notice in the Description page of Project Settings.


#include "CoinsGM.h"

#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CoinClasssC.h"

ACoinsGM::ACoinsGM()
{
	//Set this actor to call the tick 
	PrimaryActorTick.bCanEverTick = true;

	MusicAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("Audio Component"));
	
	
}

void ACoinsGM::CountdownTick()
{
	CallTimerUpdate();
	//
	if (TimeRemaining != 0)
	{
		TimeRemaining--;
	}
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(5, 0.5f, FColor::White, TEXT("El tiempo se Acaba!."));
	}
	if (TimeRemaining == 0 && GEngine)
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		GEngine->AddOnScreenDebugMessage(3, 11.0f, FColor::Yellow, TEXT("El tiempo se termino!."));
	}

		
}

void ACoinsGM::CallTimerUpdate()//llamar a BluePrint desde c++
{
	UWorld* World = GetWorld();
	if (World != nullptr)
	{
		//proporciona funcioines estaticas para manejar el juego, world es el puntero al mundo actual 
		AGameModeBase* GameMode = UGameplayStatics::GetGameMode(World);

		if (GameMode != nullptr)
		{
			//Encontramos el nombre de la funcion y apuntamos a ella
			UFunction* BPFunctionName = GameMode->FindFunction(FName("TimerUpdate"));

			if (BPFunctionName)
			{
				//procesamos el evento bpfunctionname, processEvent activa la funcion
				GameMode->ProcessEvent(BPFunctionName, nullptr);
			}
			
		}

	}
}


void ACoinsGM::BeginPlay()
{
	Super::BeginPlay();

	GetAllCoinsInWorld(ACoinClasssC::StaticClass());
	
	/*al iniciar el juego se llama la funcion coundowntick, con un parametro boleano para detener el loop*/
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ACoinsGM::CountdownTick, 1.0, true);

	if (MusicSound)
	{
		MusicAudioComponent->SetSound(MusicSound);

		MusicAudioComponent->Play();
	}
		
}

//This function is called 1 time per FPS
void ACoinsGM::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (GEngine != nullptr)
	{
		GEngine->AddOnScreenDebugMessage(1, 0.9f, FColor::Emerald,
	FString::Printf(TEXT("Tiempo restante: %d"), TimeRemaining));
	}
	
}

void ACoinsGM::CoinsCounterC()//funcion que cuenta los coins 
{
	CoinsGatheredC++;

	UWorld* World = GetWorld();
	if (World)
	{
		AGameModeBase* GameMode = UGameplayStatics::GetGameMode(World);
		if (GameMode)
		{
			//busca y guarda la funcion de BluePrint que esta en unreal
			UFunction* BPFunctionName = GameMode->FindFunction(FName("CoinsGatheredUpdate"));
			if (BPFunctionName)
			{
				//hace que el que se llame a la funcon guardada en BPFunction 
				GameMode->ProcessEvent(BPFunctionName, nullptr);
			}
		}
	}

	WinningConditionCheck();
}

void ACoinsGM::WinningConditionCheck()
{
	if (CoinsGatheredC == CoinsNeededC && TimeRemaining != 0)
	{
		//se llama a la funcion de BP que Muestra el mensage de ganar
		UWorld* World = GetWorld();
		if (World)
		{
			AGameModeBase* GameMode = UGameplayStatics::GetGameMode(World);
			FadeOutSong(FadeOutTime);
			
			if (GameMode)
			{
				//busca y guarda la funcion de BluePrint que esta en unreal
				UFunction* BPFunctionName = GameMode->FindFunction(FName("WinningShowMessage"));
				if (BPFunctionName)
				{
					//hace que el que se llame a la funcon guardada en BPFunction 
					GameMode->ProcessEvent(BPFunctionName, nullptr);

					//para impedir el movienmiento al ganar

					//despues se obtiene el Player controller 
					APlayerController* PlayerController = World->GetFirstPlayerController();
					if (PlayerController)
					{
						//obtengo el pawn del player controller 
						APawn* PlayerPawn = PlayerController->GetPawn();
						if (PlayerPawn)
						{
							//se pasa el pawn obtenido 
							DisablePlayerInput(PlayerPawn);
						}
					}

				}
			}
		}
	}
}

void ACoinsGM::FadeOutSong(float FadeOutValue)
{
	 if (MusicAudioComponent)
	 {
	 	 //baja el sonido eventualemnte hasta llegar al segundo parametro
		 MusicAudioComponent->FadeOut(FadeOutValue, FadeOutTime);
	 }
}

void ACoinsGM::GetAllCoinsInWorld(TSubclassOf<AActor> ActorClass)
{
	TArray<AActor*> FoundCoins;

	UWorld* World = GetWorld();
	if (World)
	{
		UGameplayStatics::GetAllActorsOfClass(World, ActorClass, FoundCoins);
		CoinsFound = FoundCoins.Num();
	}
}

void ACoinsGM::DisablePlayerInput(APawn* Player)
{
	if (Player)
	{
		//se obtiene el player controler actual, que controla el jugador
		APlayerController* PlayerController = Cast<APlayerController>(Player->GetController());
		if (PlayerController)
		{
			Player->DisableInput(PlayerController);
		}
	}
}


