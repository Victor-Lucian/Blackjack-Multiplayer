#pragma once

#include <memory>
#include <optional>
#include <vector>

#include <SFML/Graphics.hpp>

#include <Backend/INetworkClient.h>
#include <app/app_context.h>
#include <game/network_events.h>
#include <screens/lobby_screen_base.h>
#include <ui/button.h>
#include <ui/text_input.h>

namespace Frontend {
    // Jocul în rețea, la un jucător: își scrie numele și adresa gazdei, se conectează, apoi
    // vede cine mai e în joc până când gazda apasă Start.
    // Conectarea și mesajele sunt în Backend (INetworkClient); ecranul doar le arată.
    class JoinLobbyScreen : public LobbyScreenBase {
       public:
        explicit JoinLobbyScreen(AppContext context);

        void handleEvent(const sf::Event& event) override;
        void update(float dt) override;
        void draw(sf::RenderTarget& target) override;
        bool isTypingText() const override;

       private:
        void applyPendingActions();
        void connect();
        // Înapoi la câmpurile de conectare, cu un mesaj de eroare.
        void disconnect(const sf::String& error);
        void openTable();

        TextInput m_addressInput;
        Button m_connectButton;

        std::shared_ptr<Backend::INetworkClient> m_client;  // nullptr = neconectat
        std::shared_ptr<NetworkEvents> m_events;

        bool m_connectRequested = false;
        bool m_gameStarted = false;
        // Legătura s-a închis în timpul unui anunț; o tratăm după ce se termină Update().
        std::optional<sf::String> m_disconnectError;
    };
}  // namespace Frontend
