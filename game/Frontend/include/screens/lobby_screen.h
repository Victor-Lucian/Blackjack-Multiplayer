#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include <SFML/Graphics.hpp>

#include <app/app_context.h>
#include <screens/lobby_screen_base.h>
#include <ui/button.h>

namespace Frontend {
    // Ecranul în care se adaugă jucătorii (1-4) înainte de masă.
    class LobbyScreen : public LobbyScreenBase {
       public:
        static constexpr std::size_t kMaxPlayers = 4;

        explicit LobbyScreen(AppContext context);

        void handleEvent(const sf::Event& event) override;
        void update(float dt) override;
        void draw(sf::RenderTarget& target) override;
        bool isTypingText() const override { return m_nameInput.isFocused(); }

       private:
        // Butoanele doar marchează ce s-a cerut; modificăm lista după ce s-a terminat
        // parcurgerea butoanelor, ca să nu ștergem un buton în timp ce îi rulează callback-ul.
        void applyPendingActions();
        void tryAddPlayer();
        void removePlayer(std::size_t index);
        void rebuildPlayerRows();

        Button m_addButton;
        Button m_startButton;

        std::vector<Button> m_removeButtons;

        bool m_addRequested = false;
        std::optional<std::size_t> m_removeRequested;
        bool m_startRequested = false;
    };
}  // namespace Frontend
