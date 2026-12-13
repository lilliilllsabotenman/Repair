call "C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\Clean.bat" RepairEditor Win64 Development "%~dp0Repair.uproject" -waitmutex
call "C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\Build.bat" RepairEditor Win64 Development "%~dp0Repair.uproject" -waitmutex
