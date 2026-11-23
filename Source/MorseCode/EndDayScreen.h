#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EndDayScreen.generated.h"

DECLARE_DELEGATE(FStartNextDayButtonPressedSigniture)

class UUI_FadeToBlack;

UCLASS()
class MORSECODE_API AEndDayScreen : public AActor
{
	GENERATED_BODY()
	
public:	

	FStartNextDayButtonPressedSigniture StartNextDayButtonPressedEvent;

	AEndDayScreen();

	/**
		Sets the values for the Total, Correct and Incorrct values
		@param total The total amount of morse code for today, as an int
		@param correct The total amount of correct answers for today, as an int
		@param incorrect The total amount of incorrect answers for today, as an int
	*/
	UFUNCTION(BlueprintCallable)
	void SetValuesForWidget(int total, int correct, int incorrect);

	/**
		Call to play or reverse the fade animation for the end of the day screen
		@param bPlayAnimationForward True = Play animation forward, False = Play animation in reverse
	*/
	UFUNCTION(BlueprintCallable)
	void PlayFadeAnimation(bool bPlayAnimationForward);

protected:

	virtual void BeginPlay() override;

	/** Class of the Fade To Black widget, used to create the widget */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UUserWidget> fadeToBlackWidgetClass;

	/** Reference to the widget created */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UUI_FadeToBlack* fadeToBlackWidget;

	/** Called when the Start new day button in the widget is pressed, executes StartNextDayButtonPressedEvent */
	UFUNCTION(BlueprintCallable)
	void NewDayButtonPressed();

};
