#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Clock.generated.h"

class ATimeManager;
class UUI_Clock;
class UWidgetComponent;
class UStaticMeshComponent;

UCLASS()
class MORSECODE_API AClock : public AActor
{
	GENERATED_BODY()
	
public:	

	AClock();

protected:

	virtual void BeginPlay() override;

	/** The base mesh of the clock */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clock")
	UStaticMeshComponent* clockMesh;

	/** The widget component that holds the UI_Clock widget */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clock")
	UWidgetComponent* clockWidgetComp;

	/** A reference to the TimeManager in the world, used to bind delegates */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clock")
	ATimeManager* timeManagerActor;

	/** The UI_Clock widget, used to set the time variables */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Clock")
	UUI_Clock* clockUIWidget;

	/** Class of the UI_Clock, used to create the widget */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Clock")
	TSubclassOf<UUI_Clock> clockUIClass;

	/** Called at begin play to set the TimeManager and Create the Widget */
	UFUNCTION(BlueprintCallable)
	void SetTimeManagerAndWidget();

	/** Called from a delegate bound from the Time manager to progress time */
	UFUNCTION(BlueprintCallable)
	void ProgressTimeInUI();

	/** Called from a delegate bound from the Time manager to reset the clock */
	UFUNCTION(BlueprintCallable)
	void ResetTimeInUI();

	/** Called from a delegate bound from the Time manager to get the hour that the day ends */
	UFUNCTION(BlueprintCallable)
	void SetHourToEndDay(int endHour);
};