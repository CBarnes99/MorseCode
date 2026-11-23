#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "I_Interactable.h"
#include "GameplayTagContainer.h"
#include "SelectionSwitch.generated.h"

class UStaticMeshComponent;
class UAudioComponent;
class UTimelineComponent;
class UCurveVector;

DECLARE_DELEGATE_OneParam(FSwitchToggledSigniture, ASelectionSwitch*)

UCLASS()
class MORSECODE_API ASelectionSwitch : public AActor, public II_Interactable
{
	GENERATED_BODY()
	
public:	

	ASelectionSwitch();

	/** When the button is pressed, execute this delegate */
	FSwitchToggledSigniture SwitchToggledEvent;

	/** Base mesh for the switch */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* switchBaseMesh;

	/** Handle mesh for the switch */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* switchHandleMesh;

	/** The mesh for the light to indicate if the button is enabled */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* lightMesh;

	/** Data table that holds the materials for the light */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UDataTable* lightsMaterialsDataTable;

	/** The current material used for the light */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UMaterialInstance* currentLightMaterial;

	/** The gameplay tag that corrisponds to the morse code actor */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "MorseCode")
	FGameplayTag morseCodeActorUniqueTag;

	/** A check for if the switch is interactable or not, updated by the Input Selection System */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	bool bIsSwitchEnabled;

	/** A Check for if the switch us currently in use or not */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MorseCode")
	bool bIsSwitchActive;

	/** Audio component for the on and off sfx */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "SFX")
	UAudioComponent* audioComponent;

	/** The sound effect for when the switch is turned on */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SFX")
	USoundBase* switchOnSFX;

	/** The sound effect for when the switch is turned on */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SFX")
	USoundBase* switchOffSFX;

	/** The sound effect for when the switch is turned on */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SFX")
	USoundBase* switchEnabledSFX;
	
	/** When interact is called but the player, presses button and calls SwitchTriggered */
	virtual void Interact(AActor* interactor) override;

	/** 
		Called to either enable or disable the Selection Switch 
		@param bSetSwitchEnabled True = Enable Switch, False = Disable Switch
	*/
	UFUNCTION(BlueprintCallable)
	void SetSwitchEnabledDisabled(bool bSetSwitchEnabled);

	/** Is called by interact to call SetSwitchActive or SetSwitchNotActive depending on bIsSwitchActive */
	UFUNCTION(BlueprintCallable)
	void SwitchTriggered();

	/** Sets switch to not be not active and calls PlayAnimationAndSFX in reverse */
	UFUNCTION(BlueprintCallable)
	void SetSwitchNotActive();

	/** Sets switch to not be active and calls PlayAnimationAndSFX forwards */
	UFUNCTION(BlueprintCallable)
	void SetSwitchActive();

	/** 
		Sets the lights material based on the dataTableName
		@param dataTableName The name within the data table to set the light material, as a FName
	*/
	UFUNCTION(BlueprintCallable)
	void SetLightMaterial(FName dataTableName);

protected:

	virtual void BeginPlay() override;

	/** 
		Plays the switch animation and sfx
		@param bIsSwitchActivated True = Plays animation forward and switchOnSFX, False = Plays animation in revers and switchOffSFX
	*/
	UFUNCTION(BlueprintCallable)
	void PlayAnimationAndSFX(bool bIsSwitchActivated);

	/** Timeline component in control of the switch pulling animation */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Animation")
	UTimelineComponent* switchTimelineComponent;

	/** Curve Vector used within switchTimelineComponent for the animation */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	UCurveVector* switchMovementCurve;

	/** Starting rotation of the switchHandleMesh, so that when the aniamtion is in reverse, it knows where to stop */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation")
	FRotator startingSwitchRotation;

	/** Called from the switchTimelineComponent to update the animation using the switchMovementCurve */
	UFUNCTION(BlueprintCallable)
	void HandleSwitchProgress(FVector value);
};
