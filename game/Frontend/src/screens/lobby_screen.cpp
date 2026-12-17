#include <screens/lobby_screen.h>

#include <algorithm>
#include <memory>
#include <string>
#include <utility>

#include <app/layout.h>
#include <game/local_session.h>
#include <screens/screen_manager.h>
#include <screens/table_screen.h>
#include <ui/crisp_text.h>
#include <ui/player_rows.h>
#include <ui/text_utils.h>
#include <ui/utf8.h>

namespace Frontend {
    namespace {
        // Rândul de adăugare: câmpul de text + butonul „Adaugă”, centrate.
        constexpr sf::Vector2f kInputSize{360.f, 56.f};
        constexpr sf::Vector2f kAddSize{140.f, 56.f};
        constexpr float kRowGap = 20.f;
        constexpr float kInputX = (kLogicalWidth - (kInputSize.x + kRowGap + kAddSize.x)) / 2.f;
        constexpr float kInputY = 180.f;

        // Lista de jucători.
        constexpr float kListX = kInputX;
        constexpr float kListWidth = kInputSize.x + kRowGap + kAddSize.x;
        constexpr float kListY = 290.f;
        constexpr float kListRowHeight = kPlayerRowHeight;
        constexpr sf::Vector2f kRemoveSize{48.f, 48.f};
    }  // namespace

    LobbyScreen::LobbyScreen(AppContext context)
        : LobbyScreenBase(context, utf8("Jucători"),
                          utf8("Adaugă între 1 și " + std::to_string(kMaxPlayers) + " jucători"),
                          {kInputX, kInputY}, kInputSize, utf8("Numele jucătorului"),
                          kLogicalWidth / 2.f - kBottomButtonSize.x - 20.f,
                          kInputY + kInputSize.y + 18.f),
          m_addButton(context.font, utf8("Adaugă"), {kInputX + kInputSize.x + kRowGap, kInputY},
                      kAddSize),
          m_startButton(context.font, utf8("Start"), {kLogicalWidth / 2.f + 20.f, kBottomY},
                        kBottomButtonSize) {
        m_nameInput.setOnSubmit([this] { m_addRequested = true; });

        m_addButton.setOnClick([this] { m_addRequested = true; });
        m_startButton.setOnClick([this] { m_startRequested = true; });

        rebuildPlayerRows();
    }

    void LobbyScreen::handleEvent(const sf::Event& event) {
        handleBackEvents(event);

        m_nameInput.handleEvent(event, m_context.window);
        m_addButton.handleEvent(event, m_context.window);
        m_startButton.handleEvent(event, m_context.window);
        for (Button& button : m_removeButtons) {
            button.handleEvent(event, m_context.window);
        }

        applyPendingActions();
    }

    void LobbyScreen::update(float dt) { m_nameInput.update(dt); }

    void LobbyScreen::draw(sf::RenderTarget& target) {
        drawBaseShell(target);

        m_nameInput.draw(target);
        m_addButton.draw(target);
        drawText(target, m_error);

        drawPlayerRows(target, m_context.font, m_players, {kListX, kListY}, kListWidth);
        for (const Button& button : m_removeButtons) {
            button.draw(target);
        }

        m_startButton.draw(target);
    }

    void LobbyScreen::applyPendingActions() {
        if (m_addRequested) {
            m_addRequested = false;
            tryAddPlayer();
        }

        if (m_removeRequested) {
            const std::size_t index = *m_removeRequested;
            m_removeRequested.reset();
            removePlayer(index);
        }

        if (consumeBackRequest()) {
            return;
        }
        if (m_startRequested) {
            m_startRequested = false;
            if (!m_players.empty()) {
                m_context.screens.change(std::make_unique<TableScreen>(
                    m_context, m_players, std::make_unique<LocalSession>(m_players)));
            }
        }
    }

    void LobbyScreen::tryAddPlayer() {
        if (m_players.size() >= kMaxPlayers) {
            showError(utf8("Masa e plină: maxim " + std::to_string(kMaxPlayers) + " jucători"));
            return;
        }

        const sf::String name = trimmed(m_nameInput.getText());
        if (name.isEmpty()) {
            showError(utf8("Scrie un nume înainte să adaugi jucătorul"));
            return;
        }
        if (std::find(m_players.begin(), m_players.end(), name) != m_players.end()) {
            showError(utf8("Există deja un jucător cu numele ăsta"));
            return;
        }

        m_players.push_back(name);
        m_nameInput.clear();
        m_nameInput.setFocused(true);  // click-ul pe „Adaugă” i-a luat focusul
        showError("");
        rebuildPlayerRows();
    }

    void LobbyScreen::removePlayer(std::size_t index) {
        if (index >= m_players.size()) {
            return;
        }
        m_players.erase(m_players.begin() + static_cast<std::ptrdiff_t>(index));
        showError("");
        rebuildPlayerRows();
    }

    void LobbyScreen::rebuildPlayerRows() {
        m_removeButtons.clear();
        for (std::size_t i = 0; i < m_players.size(); ++i) {
            const float rowY = kListY + static_cast<float>(i) * kListRowHeight;
            const sf::Vector2f position{kListX + kListWidth - kRemoveSize.x - 4.f,
                                        rowY + (kListRowHeight - 8.f - kRemoveSize.y) / 2.f};

            Button remove(m_context.font, "X", position, kRemoveSize);
            remove.setOnClick([this, i] { m_removeRequested = i; });
            m_removeButtons.push_back(std::move(remove));
        }

        const bool full = m_players.size() >= kMaxPlayers;
        m_addButton.setEnabled(!full);
        m_startButton.setEnabled(!m_players.empty());
    }
}  // namespace Frontend
