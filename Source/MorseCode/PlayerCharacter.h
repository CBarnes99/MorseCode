#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerStates.h"
#include "PlayerCharacter.generated.h"

class UCameraComponent;
class AStickyNote;

UCLASS()
class MORSECODE_API APlayerCharacter : public APawn
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	/** The current state the player is in, as a UPlayerState */
	UPROPERTY()
	UPlayerStates* currentState;

	/** 
		Is called when the player is needing to swtich states
		@param newPlayerState The new state the player is switching to, as an E_PlayerState
	*/
	UFUNCTION()
	void SwitchState(E_PlayerState newPlayerState);

	/** Give the player the ability to look around the environment with the mouse input */
	UFUNCTION(BlueprintCallable)
	void Look(const FInputActionValue& InputValue);

	/** Calls StateAction1 within the currentState */
	UFUNCTION(BlueprintCallable)
	void StateAction1();

	/** Calls StateAction2 within the currentState */
	UFUNCTION(BlueprintCallable)
	void StateAction2();

	/** Creates a line trace and calls the interact interface on the actor it hits */
	UFUNCTION(BlueprintCallable)
	void InteractAction();

	/** Place heldStickyNote to the surface you've interacted with */
	UFUNCTION(BlueprintCallable)
	void PlaceStickyNote();

	/** When you've got a heldStickyNote, you can start typing on that note */
	UFUNCTION(BlueprintCallable)
	void StartTyping();

	/** Called to set a new sticky note as your heldStickyNote */
	UFUNCTION(BlueprintCallable)
	void SetStickyNote(AStickyNote* newNote);

protected:

	virtual void BeginPlay() override;

	/** The player camera they see though */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UCameraComponent* playerCamera;

	/** The current sticky note you have access to */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	AStickyNote* heldStickyNote;
};
