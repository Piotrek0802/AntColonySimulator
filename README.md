# 🐜 AntColonySimulator

> Elegancka i w pełni obiektowa symulacja kolonii mrówek 2D, napisana w nowoczesnym C++.

**AntColonySimulator** to projekt edukacyjno-badawczy, którego głównym celem jest demonstracja zaawansowanych technik programowania zorientowanego obiektowo (OOP) w języku C++. Symulacja wykorzystuje bibliotekę graficzną **SFML** do renderowania środowiska oraz **ImGui** do budowy interaktywnego panelu sterowania.

---

## ✨ Główne cechy projektu

*   **Rygorystyczna Architektura OOP:** Kod opiera się na głębokim polimorfizmie, dziedziczeniu wielopoziomowym i ścisłej hermetyzacji danych.
*   **Polimorficzne Zarządzanie Stanem:** Środowisko i jednostki dziedziczą po abstrakcyjnej klasie `BaseObject`, co pozwala silnikowi na bezproblemowe zarządzanie dziesiątkami obiektów na ekranie bez sprawdzania ich typu.
*   **System Zasobów:** Implementacja "logicznego" systemu ekwipunku (`enum class`) zapewniająca stabilność pamięci przy jednoczesnym zachowaniu elastyczności zbierania (liście, jedzenie).
*   **Integracja SFML & ImGui:** Płynne połączenie logiki symulacji, rysowania 2D oraz responsywnego interfejsu graficznego w jednym oknie (z ominięciem typowych konfliktów buforowania czcionek).

---

## 🏗️ Architektura (UML Concept)

Projekt stosuje zasadę otwarte-zamknięte (Open/Closed Principle). Dodawanie nowych elementów do symulacji wymaga jedynie utworzenia nowej klasy, a nie modyfikacji głównego silnika.

*   `BaseObject` (Klasa abstrakcyjna - fundament)
    *   `Ant` (Baza dla jednostek mobilnych)
        *   `WorkerAnt` (Planowane: Zbieranie zasobów)
        *   `SoldierAnt` (Planowane: Obrona terytorium)
    *   `Resource` (Planowane: Statyczne elementy mapy)

---

## 🛠️ Wymagania i Technologie

Projekt został zbudowany z myślą o środowisku **Visual Studio** (C++20 lub nowszy). 
Do prawidłowej kompilacji wymagane są:
*   [SFML 2.6+](https://www.sfml-dev.org/) (Simple and Fast Multimedia Library)
*   [ImGui-SFML](https://github.com/SFML/imgui-sfml) (Wraz z bazowymi plikami Dear ImGui)

---

## 🚀 Jak uruchomić (Visual Studio)

1. Sklonuj repozytorium:
   `git clone https://github.com/TwojaNazwaUzytkownika/AntColonySimulator.git`
2. Upewnij się, że masz poprawnie skonfigurowane ścieżki include/lib dla SFML oraz ImGui w ustawieniach projektu (`Project -> Properties`).
3. Pliki bibliotek `.dll` (np. `sfml-graphics-d-2.dll`) muszą znajdować się w tym samym folderze co skompilowany plik `.exe`.
4. Wybierz architekturę `x64`, skompiluj projekt i uruchom.

---

## 📂 Struktura Plików

*   `AntSimulator.cpp` - Punkt wejścia (Main), pętla gry i integracja ImGui.
*   `BaseObject.h` / `.cpp` - Czysto wirtualna klasa bazowa dla obiektów fizycznych.
*   `Ant.h` / `.cpp` - Klasa dziedzicząca odpowiedzialna za ruch i rysowanie mrówek.
*   `SimulationConstants.h` - Definicje stanów i zasobów (Enums).

---

## 🎯 Planowane Funkcje (Roadmap)
- [ ] Implementacja zachowań AI opartych na prostych algorytmach roju.
- [ ] Renderowanie feromonów kierunkowych.
- [ ] Rozbudowa klas pochodnych (różne typy mrówek, np. zwiadowca, żołnierz).
