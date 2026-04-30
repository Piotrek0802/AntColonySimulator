#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <optional>

int main() {
    // 1. Okno symulacji
    sf::RenderWindow window(sf::VideoMode({ 1200, 800 }), "AntSimulator - Szach Mat");
    window.setFramerateLimit(60);

    // 2. Inicjalizacja (Ona "psuje" czcionki, czyszcząc je)
    ImGui::SFML::Init(window);

    // 3. KLUCZOWE: Dodajemy czcionkę PO inicjalizacji, 
    // dzięki czemu obejdziemy błąd "Size > 0"
    ImGui::GetIO().Fonts->AddFontDefault();

    // Żadnego UpdateFontTexture! ImGui-SFML ogarnie to w locie.

    // Mrówka testowa
    sf::CircleShape ant(15.f);
    ant.setFillColor(sf::Color::Yellow);
    ant.setPosition({ 600.f, 400.f });

    sf::Clock deltaClock;

    // Pętla główna
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        // Interfejs
        ImGui::Begin("Panel Kolonii");
        ImGui::Text("Zwyciestwo! Okno stabilne.");
        if (ImGui::Button("Czas na mrowki")) {
            // Tutaj odpalimy algorytmy
        }
        ImGui::End();

        // Renderowanie
        window.clear(sf::Color(25, 25, 25));

        window.draw(ant);
        ImGui::SFML::Render(window);

        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}