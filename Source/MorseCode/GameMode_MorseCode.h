#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameMode_MorseCode.generated.h"

class ATimeManager;
class AEndDayScreen;
class APlayerController_MorseCode;
class UUI_TutorialScreen;

UCLASS()
class MORSECODE_API AGameMode_MorseCode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	
	/** This is called when either all the Morse Code is done for the day, or the time has reached the end of the day */
	UFUNCTION(BlueprintCallable)
	void CallDayEnded();

	/** Called to set all the new day information within the time manager */
	UFUNCTION(BlueprintCallable)
	void DayStart();

	/** A check to see if there is another in game day */
	UFUNCTION(BlueprintCallable)
	bool SetNewDayInformation();

	/** Called from the start button to start a new day */
	UFUNCTION(BlueprintCallable)
	void CallToStartNewDayWithDelay();

protected:
	
	virtual void StartPlay() override;

	/** Refrence to the current player controller */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	APlayerController_MorseCode* playerController;

	/** Reference to the time manager in the world */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	ATimeManager* timeManager;

	/** A value to delay the start of a new day, as a float */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float delayToStartNewDay;

	/** A check to see if the current day has ended or not, as a bool */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bHasDayEnded;

	/** Used to skip the tutorial when developing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bSkipTutorial;

	/** Reference to the end screen actor to play and reverse the end day screen widget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	AEndDayScreen* endDayScreenActor;

	/** Class of the endTechDemoWidget, used to create the widget at the end of the tech demo */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UUserWidget> endTechDemoWidgetClass;

	/** Class of the startTechDemoWidgetClass, used to create the widget at the start of the tech demo */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UUserWidget> startTechDemoWidgetClass;

	/** The tutorial widget, kept the reference so it can be removed from the screen */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UUI_TutorialScreen* techDemoWidget;

	/** Class of the retical widget, created at begin play */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UUserWidget> reticalWidgetClass;

	/** Called from the timer set within CallToStartNewDayWithDelay, then calles StartDay within the timer manager */
	UFUNCTION(BlueprintCallable)
	void SetNewDayMorseCodeInfo();

	/** 
		Called to enable or disable player movement
		@param bEnable True = Enable Movement, False = Disable movement
	*/
	UFUNCTION(BlueprintCallable)
	void EnablePlayerMovement(bool bEnable);

	/** Called when UI button is pressed within the techDemoWidget to start the next day. Or if bSkipTutorial is true, this is called on StartPlay */
	UFUNCTION(BlueprintCallable)
	void OnTutorialEnd();

	FTimerHandle DelayForNewDayTimerHandle;
};
