#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "F_MorseCodeStringsAndEncryption.h"
#include "MorseCodeInputSelectionSystem.generated.h"

DECLARE_DELEGATE_TwoParams(FOnAcceptOrRejectRecievedSigniture, bool /* value */, FString /* Morse Code String */)
DECLARE_DELEGATE_TwoParams(FAmountOfMorseCodeAndKeyForTodaySigniture, int /* The value of the amount of morse code for today */, FString /* Current Key */)

class UChildActorComponent;
class ASelectionSwitch;
class AMorseCodeActor;
class AAcceptOrReject;

UCLASS()
class MORSECODE_API AMorseCodeInputSelectionSystem : public AActor
{
	GENERATED_BODY()
	
public:	

	AMorseCodeInputSelectionSystem();

	/** Called only when MorseCodeSignalAcceptOrReject is called and sends the signel to the AcceptOrRejectResults Actor */
	FOnAcceptOrRejectRecievedSigniture OnAcceptOrRejectRecievedEvent;
	/** Called to send the amount of morse code to the Accept Or Reject Results */
	FAmountOfMorseCodeAndKeyForTodaySigniture AmountOfMorseCodeAndKeyForTodayEvent;

	/** The main mesh for the actor */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* baseMesh;

	/** The Selection Switch actor as a child actor */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UChildActorComponent* switchComponent1;

	/** The Selection Switch actor as a child actor */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UChildActorComponent* switchComponent2;

	/** The Selection Switch actor as a child actor */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UChildActorComponent* switchComponent3;

	/** The actor that accepts or rejects the morse code that is currently being signaled */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	AAcceptOrReject* acceptOrRejectActor;

	/** When Switch is interacted with, toggle morse code actor on or off */
	UFUNCTION(BlueprintCallable)
	void SwitchInteractedToggleMorseCode(ASelectionSwitch* switchToggled);

	/** When the time manager finds a correct time, sends information to this actor to enable switch and sets information in the morse code actor */
	UFUNCTION(BlueprintCallable)
	void CheckIfMorseCodeSwitchesAreAvailable();

	/**
		Called from timer manager to call AmountOfMorseCodeAndKeyForTodayEvent
		@param amount The amount of Morse Code for today, as an int
		@param key The current key for today, as a FString
	*/
	UFUNCTION(BlueprintCallable)
	void SetAmountOfMorseCodeAndKeyForToday(int amount, FString key);

	/** 
		Adds morse code information to the pool the checks if there is an available Morse Code Actor to send that information to
		@param morseCodeData The information required for Morse Code, as a F_MorseCodeStringsAndEncryption&
	*/
	UFUNCTION(BlueprintCallable)
	void AddMorseCodeInformationToPool(F_MorseCodeStringsAndEncryption& morseCodeData);

	/** Turns off and disables all the Morse Code Actors */
	UFUNCTION(BlueprintCallable)
	void DisableAllMorseCodeActors();

protected:
	
	virtual void BeginPlay() override;

	/** An array of all the button actors */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	TArray<ASelectionSwitch*> switchArray;

	/** An array of all the morse code actors */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	TArray<AMorseCodeActor*> morseCodeActorsArray;

	/** The current morse code actor in use */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	AMorseCodeActor* currentMorseCodeActor;

	/** The current Selection Switch actor in use */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	ASelectionSwitch* currentSwitchActor;

	/** A pool of avaliable morse code infromation, is used within CheckIfMorseCodeSwitchesAreAvailable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	TArray<F_MorseCodeStringsAndEncryption> morseCodeInformationPool;

	/** Called at BeginPlay to get all the switches from the child actors and bind their delegates */
	UFUNCTION(BlueprintCallable)
	void AddSwitchesToArrayAndBindDelegates();

	/** Gets all the morse code actors in the world and sets them in morseCodeActorsArray */
	UFUNCTION(BlueprintCallable)
	void SetAllMorseCodeActors();

	/** Only called when the delagate from acceptOrRejectActor is called */
	UFUNCTION(BlueprintCallable)
	void MorseCodeSignalAcceptOrReject(bool bAccept);

	/** Disables the current morse code actor and selection switch in use */
	UFUNCTION(BlueprintCallable)
	void DisableCurrentMorseCodeActors();
};
