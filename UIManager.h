#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdint>
#include "SimulationConstants.h"
#include "BaseObject.h"
#include "Anthill.h"

/**
 * @brief Zarzadza calym interfejsem uzytkownika (UI).
 *
 * Odpowiada za rysowanie paneli: mapy, statystyk, wykresu populacji
 * i sterowania. Obsluguje klikniecia myszy i wpisywanie tekstu.
 */
class UIManager {
private:
    sf::Font m_font; ///< Czcionka uzywana do rysowania tekstow.

    sf::View m_mapView;      ///< Widok obszaru mapy (lewy-gorny, 75%x70%).
    sf::View m_statsView;    ///< Widok panelu statystyk (prawy-gorny, 25%x70%).
    sf::View m_graphView;    ///< Widok wykresu populacji (lewy-dolny, 75%x30%).
    sf::View m_controlsView; ///< Widok panelu sterowania (prawy-dolny, 25%x30%).

    BaseObject* m_selectedObj = nullptr; ///< Aktualnie zaznaczony obiekt na mapie.
    bool m_showResults = false;          ///< Czy pokazywac panel wynikow zamiast statystyk.
    int  m_selectedGraphIdx = 3;         ///< Aktywna seria wykresu: 0=Red 1=Blue 2=Green 3=All.

    std::vector<int> m_popHistoryRed;   ///< Historia populacji czerwonej kolonii.
    std::vector<int> m_popHistoryBlue;  ///< Historia populacji niebieskiej kolonii.
    std::vector<int> m_popHistoryGreen; ///< Historia populacji zielonej kolonii.
    sf::Clock m_graphTimer; ///< Zegar do probkowania populacji co sekunde.

    /// @brief Definicja przycisku UI.
    struct Button {
        sf::FloatRect rect;   ///< Prostokat przycisku (pozycja + rozmiar).
        std::string label;    ///< Napis na przycisku.
        UIAction action;      ///< Akcja wywolywana po kliknieciu.
        sf::Color colorFrom;  ///< Glowny kolor tla przycisku.
        sf::Color colorTo;    ///< Kolor obramowania / hover.
    };
    std::vector<Button> m_controlsButtons; ///< Przyciski panelu sterowania.
    std::vector<Button> m_graphButtons;    ///< Przyciski wyboru kolonii na wykresie.

    bool m_isTypingSpeed = false;   ///< Czy uzytkownik wpisuje predkosc.
    std::string m_speedInputText = "1"; ///< Aktualna zawartosc pola predkosci.
    sf::FloatRect m_speedInputRect = {{20.f, 90.f}, {140.f, 36.f}}; ///< Prostokat inputa.

    // ---- Prywatne metody rysowania ----

    /// @brief Rysuje ciemny panel z obramowaniem.
    void drawPanel(sf::RenderWindow& window, sf::Vector2f pos, sf::Vector2f size,
                   sf::Color fill, sf::Color border) const;

    /// @brief Rysuje jeden przycisk (tlo + tekst, bez artefaktow).
    void drawButton(sf::RenderWindow& window, const Button& btn) const;

    /// @brief Rysuje tekst z cieniem dla lepszej czytelnosci.
    void drawShadowText(sf::RenderWindow& window, const std::string& str,
                        unsigned int size, sf::Vector2f pos, sf::Color color) const;

    /// @brief Rysuje panel statystyk zaznaczonego obiektu.
    void drawStatsPanel(sf::RenderWindow& window, const std::vector<Anthill*>& anthills) const;

    /// @brief Rysuje panel wynikow wszystkich kolonii.
    void drawResultsPanel(sf::RenderWindow& window, const std::vector<Anthill*>& anthills) const;

    /// @brief Rysuje panel wykresu populacji.
    void drawGraphPanel(sf::RenderWindow& window) const;

    /// @brief Rysuje panel przyciskow sterowania.
    void drawControlsPanel(sf::RenderWindow& window) const;

public:
    /// @brief Konstruktor – inicjalizuje czcionke, viewporty i przyciski.
    UIManager();

    /// @brief Aktualizuje viewporty po zmianie rozmiaru okna.
    void handleResize(unsigned int width, unsigned int height);

    /// @brief Obsluguje klikniecie myszy i zwraca wywolana akcje.
    UIAction handleMouseClick(sf::Vector2i mousePos, sf::RenderWindow& window);

    /// @brief Obsluguje wpisywanie znakow do pola predkosci.
    void handleTextEntered(std::uint32_t unicode);

    /// @brief Zwraca tekst wpisany w polu predkosci.
    std::string getSpeedInputText() const { return m_speedInputText; }

    /// @brief Dodaje probke populacji do historii (co sekunde).
    void updateGraphs(const std::vector<Anthill*>& anthills);

    /// @brief Czysci historie wykresu (np. po resecie).
    void resetGraphs() {
        m_popHistoryRed.clear();
        m_popHistoryBlue.clear();
        m_popHistoryGreen.clear();
    }

    /// @brief Przelacza panel wynikow wlaczony/wylaczony.
    void toggleResults() { m_showResults = !m_showResults; }

    /// @brief Rysuje wszystkie panele UI (nie rysuje obiektow mapy).
    void draw(sf::RenderWindow& window,
              const std::vector<BaseObject*>& objects,
              const std::vector<Anthill*>& anthills);

    /// @brief Ustawia zaznaczony obiekt (klikniety na mapie).
    void setSelectedObject(BaseObject* obj) { m_selectedObj = obj; }

    /// @brief Zwraca aktualnie zaznaczony obiekt.
    BaseObject* getSelectedObject() const { return m_selectedObj; }

    /// @brief Zwraca widok mapy (do mapowania wspolrzednych myszy).
    sf::View getMapView() const { return m_mapView; }
};