#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MessageFromBoss.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class UWidgetComponent;
class UUI_MessageFromBoss;

UCLASS()
class MORSECODE_API AMessageFromBoss : public AActor
{
	GENERATED_BODY()
	
public:	

	AMessageFromBoss();



protected:

	virtual void BeginPlay() override;

	/** SceneRoot used to alow everything it move correctly within editor, set as root component */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	USceneComponent* sceneRoot;

	/** Mesh for the Message to display on */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UStaticMeshComponent* baseMesh;

	/** The class of the messageWidget, created on begin play */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TSubclassOf<UUserWidget> widgetClass;

	/** Widget component to display messageWidget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UWidgetComponent* messageWidgetComp;

	/** The created message widget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UUI_MessageFromBoss* messageWidget;

	/** The key that needs to be within the Morse Code for it to be correct, as a FString */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FString key;

	/** The data table that holds todays message from the boss */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UDataTable* dailyMessageDataTable;

	/** Called on BeginPlay to Create the widget and set it within the widget component*/
	UFUNCTION(BlueprintCallable)
	void SetupWidget();

	/** Called on begin play to bind delegats to the time manager */
	UFUNCTION(BlueprintCallable)
	void BindDelegates();

	/** 
		Called from a delegate from the timer manager to set the key for today
		@param newKey The new key for today, as a FString
	*/
	UFUNCTION(BlueprintCallable)
	void SetKey(FString newKey);

	/**
		Called from a delegate from the timer manager to set todays message based on the day
		@param currentDay The current day that the game is on, as an int
	*/
	UFUNCTION(BlueprintCallable)
	void SetCurrentMessageForUI(int currentDay);
};
