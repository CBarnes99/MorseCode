#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_TutorialScreen.generated.h"

DECLARE_DELEGATE(FOnTutorialEndSigniture)

class UButton;

UCLASS()
class MORSECODE_API UUI_TutorialScreen : public UUserWidget
{
	GENERATED_BODY()
	

public:
	
	FOnTutorialEndSigniture OnTutorialEndEvent;

	/** Button calls OnButtonPressed */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UButton* endTutorialButton;

	/** Animation to show text on screen slowly */
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* showTextAnimation;

	/** Called to play showTextAnimation */
	UFUNCTION(BlueprintCallable)
	void StartTextDisplayAnimation();

protected:

	virtual void NativeConstruct() override;

	/** Called from endTutorialButton */
	UFUNCTION(BlueprintCallable)
	void OnButtonPressed();
};
