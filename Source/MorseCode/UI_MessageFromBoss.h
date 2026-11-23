#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI_MessageFromBoss.generated.h"

class UTextBlock;

UCLASS()
class MORSECODE_API UUI_MessageFromBoss : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** Text box that shows message */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* textBox;

	/** 
		Setting the key for the day
		@param newKey The new key for the day, as a FString
	*/
	UFUNCTION(BlueprintCallable)
	void SetKey(FString newKey);

	/** 
		Message to be displayed within the text box
		@param newMessage The new message, as a FString
	*/
	UFUNCTION(BlueprintCallable)
	void SetNewMessage(FString newMessage);

protected:

	virtual void NativeConstruct() override;

	/** The key for today */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString currentKey;

	/** The message for today */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString currentMessage;

	/** Called to set the message and the key into the text box */
	UFUNCTION(BlueprintCallable)
	void SetTextBox();
};
