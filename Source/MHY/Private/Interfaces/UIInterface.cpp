// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UIInterface.h"

// Add default functionality here for any IUIInterface functions that are not pure virtual.
UPlayUIComponent* IUIInterface::GetPlayUIComponent() const
{
	return nullptr;
}

UEnemyUIComponent* IUIInterface::GetEnemyUIComponent() const
{
	return nullptr;
}
