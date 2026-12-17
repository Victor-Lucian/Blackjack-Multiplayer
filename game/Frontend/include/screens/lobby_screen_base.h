#pragma once

#include <cstddef>
#include <vector>

#include <SFML/Graphics.hpp>

#include <app/app_context.h>
#include <app/layout.h>
#include <screens/screen.h>
#include <ui/button.h>
#include <ui/felt_background.h>
#include <ui/text_input.h>

namespace Frontend {
    // Baza comună pentru ecranele de lobby (local, gazdă, client): fundal, titlu, indiciu,
    // mesaj de eroare, câmpul de nume, butonul Înapoi și lista de jucători.
    class LobbyScreenBase : public Screen {
       public:
        static constexpr std::size_t kMaxNameLength = 12;

       protected:
        static constexpr sf::Vector2f kBottomButtonSize{200.f, 64.f};
        static constexpr float kBottomY = kLogicalHeight - kBottomButtonSize.y - 40.f;
        static constexpr float kTitleY = 50.f;
        static constexpr float kHintY = 125.f;

        LobbyScreenBase(AppContext context, const sf::String& title, const sf::String& hint,
                        sf::Vector2f nameInputPos, sf::Vector2f nameInputSize,
                        const sf::String& namePlaceholder, float backButtonX, float errorY);

        void showHint(const sf::String& message);
        void showError(const sf::String& message);

        // Tratează tasta Escape și butonul Înapoi.
        void handleBackEvents(const sf::Event& event);
        // Dacă s-a cerut revenirea la meniu, schimbă ecranul și întoarce true.
        bool consumeBackRequest();

        void drawBaseShell(sf::RenderTarget& target) const;

        AppContext m_context;
        FeltBackground m_background;
        sf::Text m_title;
        sf::Text m_hint;
        sf::Text m_error;
        TextInput m_nameInput;
        Button m_backButton;
        std::vector<sf::String> m_players;
        float m_errorY = 0.f;
        bool m_backRequested = false;
    };
}  // namespace Frontend
