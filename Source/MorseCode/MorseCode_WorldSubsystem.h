#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "MorseCode_WorldSubsystem.generated.h"

UCLASS(Abstract)
class MORSECODE_API UMorseCode_WorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:

	//virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	//virtual void Deinitialize() override;


protected:

};

DECLARE_MULTICAST_DELEGATE(FOnTimeUpdatedSigniture)
DECLARE_MULTICAST_DELEGATE_OneParam(FHourToEndDaySigniture, int)
DECLARE_MULTICAST_DELEGATE(FDayResetSigniture)
DECLARE_MULTICAST_DELEGATE_OneParam(FNewKeySigniture, FString)
DECLARE_MULTICAST_DELEGATE_OneParam(FCurrentDaySigniture, int)
DECLARE_MULTICAST_DELEGATE(FDayTimeReachedSigniture)

UCLASS()
class UTimeManagerSubsystem : public UMorseCode_WorldSubsystem
{
	GENERATED_BODY()

public:
	FOnTimeUpdatedSigniture OnTimeUpdatedEvent;
	FDayResetSigniture DayResetEvent;
	FNewKeySigniture NewKeyEvent;
	FCurrentDaySigniture CurrentDayEvent;
	FHourToEndDaySigniture HourToEndDayEvent;
	FDayTimeReachedSigniture DayTimeReachedEvent;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/**
		Sets all the new day informaion and executes nessacary delegates
		@return A check to see if there is a new day available or not
	*/
	UFUNCTION(BlueprintCallable)
	bool SetNewDayInformation();

	/** Called to start the new day and start the time to call ProgressTime */
	UFUNCTION(BlueprintCallable)
	void StartNextDay();

	/** Called to stop the  */
	UFUNCTION(BlueprintCallable)
	void StopProgressingTime();

protected:

	/** Data table that holds all the days for the morse code information */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UDataTable* morseCodeDaySelectionDataTable;

	/** Data table for all the morse code information for the current day, retrieved from morseCodeDaySelectionDataTable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UDataTable* morseCodeCurrentDayDataTable;

	/** All of the Hours from the morseCodeCurrentDayDataTable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<int> allRowsOfCurrentDayHours;

	/** All of the Minutes from the morseCodeCurrentDayDataTable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<int> allRowsOfCurrentDayMinutes;

	/** All of the Row names from the morseCodeCurrentDayDataTable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<FName> allRowsOfCurrentDayName;

	/** Refrence to the Input Selection System in the world to send information to */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	class AMorseCodeInputSelectionSystem* inputSelectionSystem;

	/** Refrence to the start button to enable the button on a new day starting */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class AStartButton* startButton;

	/** Current minute in the level, used to check if morse code information is ready to be sent to the inputSelectionSystem */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int currentMinute;

	/** Current hour in the level, used to check if morse code information is ready to be sent to the inputSelectionSystem */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int currentHour;

	/** Current Day, used to get the correct Data Table from morseCodeDaySelectionDataTable */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int currentDay;

	/** The hour that will end the day if currentHour reaches that value */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "9", ClampMax = "23"))
	int hourToEndDay;

	/** A value that dictates how long an in game minute is */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float amountOfSecondsToProgressTime;

	/** A value that checks every 'x' in game minutes to see if theres an avalible MorseCodeActor within inputSelectionSystem to send morse code information to */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int minutesToCheckToAddMorseCode;

	FTimerHandle ProgressTimeTimerHandle;

	virtual void BeginPlay() override;

	/** Called to reset all the information to its defualt value */
	UFUNCTION(BlueprintCallable)
	void ResetDayInformation();

	/** Called every 'amountOfSecondsToProgressTime' seconds to increace the currentMinute */
	UFUNCTION(BlueprintCallable)
	void ProgressTime();


};

UCLASS()
class UAcceptOrRejectSubsystem : public UMorseCode_WorldSubsystem
{
	GENERATED_BODY()
public:


protected:


};