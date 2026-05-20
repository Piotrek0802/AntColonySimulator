# Ant Colony Simulator 🐜

Projekt symulacji kolonii mrówek opartej na algorytmach stygmergii i komunikacji feromonowej, realizowany w C++ z wykorzystaniem bibliotek **SFML** oraz **ImGui**.

## 🚀 O Projekcie
Celem aplikacji jest wizualizacja złożonych zachowań stadnych mrówek wyłaniających się z prostych reguł indywidualnych. Projekt kładzie duży nacisk na czystą architekturę obiektową i wykorzystanie polimorfizmu.

### Kluczowe funkcjonalności (w rozwoju):
*   **Hierarchia mrówek**: Scout, Soldier oraz Carrier – każda o innych parametrach.
*   **System feromonów**: Dynamiczne ślady zapachowe (jedzenia i domu) z mechanizmem parowania.
*   **Interaktywne środowisko**: Zasoby (Liście, Woda) oraz zagrożenia w postaci Predatorów.
*   **Zaawansowane UI**: Panel statystyk i sterowania symulacją w czasie rzeczywistym.

## 🛠️ Technologie
*   **Język**: C++ 20
*   **Grafika**: SFML (Simple and Fast Multimedia Library)
*   **UI**: ImGui + ImGui-SFML
*   **Środowisko**: Visual Studio 2022

## 📁 Architektura Systemu
Symulacja opiera się na uniwersalnej klasie bazowej `BaseObject`:
*   `BaseObject` – Abstrakcyjny fundament z wirtualnymi metodami `draw()` i `update()`.
*   `SimulationEngine` – "Serce" projektu zarządzające wszystkimi obiektami i pętlą główną.
*   `SimulationConstants` – Centralne miejsce konfiguracji stanów i typów (Enums).

## ⚙️ Instalacja
1. Sklonuj repozytorium: 
   `git clone https://github.com/Piotrek0802/AntColonySimulator.git`
2. Otwórz `AntColonySimulator.sln` w Visual Studio 2022.
3. Skonfiguruj ścieżki do bibliotek SFML i ImGui w ustawieniach projektu.
4. Uruchom w konfiguracji **Debug/Release x64**.

---
*Autor: [Piotrek0802](https://github.com/Piotrek0802)*