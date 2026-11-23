#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "I_Interactable.h"
#include "F_ButtonMaterials.h"
#include "StartButton.generated.h"

class UStaticMeshComponent;

UCLASS()
class MORSECODE_API AStartButton : public AActor, public II_Interactable
{
	GENERATED_BODY()
	
public:	
	AStartButton();

	/** Called to enable the button from the time manager */
	UFUNCTION(BlueprintCallable)
	void SetButtonToEnabled();

protected:
	virtual void BeginPlay() override;

	virtual void Interact(AActor* interactor) override;

	/** Base mesh of the button */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* buttonMesh;

	/** A check to see if the button is enabled */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool bIsEnabled;

	/** A Data Table containing matierals to show whether the button is enabled or disabled */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UDataTable* buttonMaterialsDT;

	/**
		Sets the buttons material based on if its enabled or disabled
		@param colourName The name of the row in the buttonMaterialsDT, as a FName
	*/
	UFUNCTION(BlueprintCallable)
	void SetButtonMaterial(FName colourName);

	/** Set the button to disabled */
	UFUNCTION(BlueprintCallable)
	void SetButtonToDisabled();

};
