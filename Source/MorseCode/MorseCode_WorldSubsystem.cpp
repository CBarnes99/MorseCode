#include "MorseCode_WorldSubsystem.h"

void UTimeManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	currentMinute = 0;
	currentHour = 9;
	currentDay = 0;
	hourToEndDay = 17;
	amountOfSecondsToProgressTime = 1.f;
	minutesToCheckToAddMorseCode = 5;
}

void UTimeManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

bool UTimeManagerSubsystem::SetNewDayInformation()
{
	return false;
}

void UTimeManagerSubsystem::StartNextDay()
{

}

void UTimeManagerSubsystem::StopProgressingTime()
{

}

void ResetDayInformation()
{

}

void ProgressTime()
{

}
