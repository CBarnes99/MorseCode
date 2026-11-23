#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "PlayerController_MorseCode.generated.h"

class UInputMappingContext;
class UInputAction;
class APlayerCharacter;

UCLASS()
class MORSECODE_API APlayerController_MorseCode : public APlayerController
{
	GENERATED_BODY()
	
public:

	/** A Reference to the player character, set OnPossess */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	APlayerCharacter* playerCharacter;

	/** 
		Call to enable or disable the main mapping context
		@param bEnable True = Enable mapping context, False = Disable mapping context
	*/
	UFUNCTION(BlueprintCallable)
	void EnableMappingContext(bool bEnable);

protected:
	
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;

	/** The primary mapping context used */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* primaryMappingContext;

	/** Input Action in control of looking around using mouse input */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* lookAction;

	/** Input Action in control of the LMB */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* LMBAction;

	/** Input Action in control of the RMB */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* RMBAction;

	/** Player starting rotation set within OnPossess, used to reset look rotation on a new day */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FRotator playerStartingRotation;

	/** Look action called with mouse input */
	UFUNCTION(BlueprintCallable)
	void Look(const FInputActionValue& InputValue);

	/** Calls StateAction1 within Player Character with LMB */
	UFUNCTION(BlueprintCallable)
	void CallStateAction1();

	/** Calls StateAction2 within Player Character with RMB */
	UFUNCTION(BlueprintCallable)
	void CallStateAction2();

	/** Set the player rotation */
	UFUNCTION(BlueprintCallable)
	void SetPlayerLookAtRotation();
};
