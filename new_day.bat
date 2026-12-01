@echo off
rem new_day.bat -- launcher for new_day.ps1 (bypasses execution policy
rem for this invocation only; no system setting is changed).
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0new_day.ps1" %*
