#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_Clock.generated.h"

DECLARE_DELEGATE(FTimeReachedSigniture)

class UTextBlock;
class UWidgetAnimation;

UCLASS()
class MORSECODE_API UUI_Clock : public UUserWidget
{
	GENERATED_BODY()
	
public:

	FTimeReachedSigniture FTimeReachedEvent;

	/** Text box for the time */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* timeAsText;
	
	/** Called to increace the minute hand and checks if the time has reached hourToEndDay */
	UFUNCTION(BlueprintCallable)
	void ProgressTime();

	/** Called to reset to defualt values ready for a new day */
	UFUNCTION(BlueprintCallable)
	void ResetClock();

	/**
		Sets hourToEndDay
		@param endHour The hour to end the current day
	*/
	UFUNCTION(BlueprintCallable)
	void SetHourToEndDay(int endHour);

	/** Widget aniamtion that flickers the clock when within the final hour  */
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* timeFlicker;

protected:

	virtual void NativeConstruct() override;

	/** The current hour */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int hour;

	/** The current minute */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int minute;

	/** The hour that ends the current day */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int hourToEndDay;

	/** A check to see if the timeFlicker animation is playing */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsFlickering;

	/** Called to start the flicker animation */
	UFUNCTION(BlueprintCallable)
	void StartFlickerAnimation();
};
