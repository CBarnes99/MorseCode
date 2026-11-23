#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_FadeToBlack.generated.h"

DECLARE_DELEGATE(FNewDayButtonPressedSigniture);

class UWidgetAnimation;
class UTextBlock;
class UButton;
class UOverlay;

UCLASS()
class MORSECODE_API UUI_FadeToBlack : public UUserWidget
{
	GENERATED_BODY()
	
public:

	FNewDayButtonPressedSigniture NewDayButtonPressedEvent;

	/** Animation to show the score at the end of the day */
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* fadeToBlackAnimation;

	/**
		Called to play fadeToBlackAnimation forwards or reverse
		@param bPlayForward True = Play animation forwards, False = Play animation in reverse
	*/
	UFUNCTION(BlueprintCallable)
	void PlayFadeAnimation(bool bPlayForward);

	/**
		Set all the values: Total amount, correct amount and incorrect amount
		@param total Total amount of morse code for today
		@param correct Total amount of correct answers
		@param incorrect Total amount of incorrect answers
	*/
	UFUNCTION(BlueprintCallable)
	void SetValues(int total, int correct, int incorrect);

protected:

	virtual void NativeConstruct() override;

	/** Total amount of morse code for today */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int totalMorseCode;

	/** Total amount of correct answers */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int correctAmount;

	/** Total amount of incorrect answers */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int incorrectAmount;

	/** Text that shows correct amount */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* correctText;

	/** Text that shows incorrect amount */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* incorrectText;

	/** Text that shows amount missed */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* missedText;

	/** Button that calls OnButtonPressed */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UButton* startNextDayButton;

	/** Top overlay used with animation only */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UOverlay* topTextOverlay;

	/** Bottom overlay used with animation only */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UOverlay* bottomTextOverlay;

	/** Called within SetValues to set the text boxes */
	UFUNCTION(BlueprintCallable)
	void SetTextBoxes();

	/** When button is pressed, this called */
	UFUNCTION(BlueprintCallable)
	void OnButtonPressed();
};
