#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_EndTechDemoScreen.generated.h"

class UWidgetAnimation;
class UTextBlock;
class UButton;

UCLASS()
class MORSECODE_API UUI_EndTechDemoScreen : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** Animation to show the end screen widget */
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* showEndScreenAnimation;

	/** Call to play the showEndScreenAnimation */
	UFUNCTION(BlueprintCallable)
	void PlayEndAnimation();

protected:

	virtual void NativeConstruct() override;

	/** Text to show */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* endText;

	/** Button to call ExitGame */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UButton* endButton;

	/** Called to quit game */
	UFUNCTION(BlueprintCallable)
	void ExitGame();
};
