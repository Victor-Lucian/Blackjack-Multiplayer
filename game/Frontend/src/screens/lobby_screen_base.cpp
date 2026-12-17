#include <screens/lobby_screen_base.h>

#include <memory>

#include <screens/menu_screen.h>
#include <screens/screen_manager.h>
#include <ui/crisp_text.h>
#include <ui/text_layout.h>
#include <ui/theme.h>
#include <ui/utf8.h>

namespace Frontend {
    LobbyScreenBase::LobbyScreenBase(AppContext context, const sf::String& title,
                                     const sf::String& hint, sf::Vector2f nameInputPos,
                                     sf::Vector2f nameInputSize, const sf::String& namePlaceholder,
                                     float backButtonX, float errorY)
        : m_context(context),
          m_title(context.font, title, Theme::kTextTitle),
          m_hint(context.font, hint, Theme::kTextBody),
          m_error(context.font, "", Theme::kTextSmall + 2),
          m_nameInput(context.font, nameInputPos, nameInputSize, kMaxNameLength),
          m_backButton(context.font, utf8("Înapoi"), {backButtonX, kBottomY}, kBottomButtonSize),
          m_errorY(errorY) {
        m_title.setFillColor(Theme::kGold);
        centerHorizontally(m_title, kTitleY);

        m_hint.setFillColor(Theme::kTextSecondary);
        centerHorizontally(m_hint, kHintY);

        m_error.setFillColor(Theme::kNegative);

        m_nameInput.setPlaceholder(namePlaceholder);
        m_nameInput.setFocused(true);

        m_backButton.setOnClick([this] { m_backRequested = true; });
    }

    void LobbyScreenBase::showHint(const sf::String& message) {
        m_hint.setString(message);
        centerHorizontally(m_hint, kHintY);
    }

    void LobbyScreenBase::showError(const sf::String& message) {
        m_error.setString(message);
        centerHorizontally(m_error, m_errorY);
    }

    void LobbyScreenBase::handleBackEvents(const sf::Event& event) {
        if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                m_backRequested = true;
            }
        }
        m_backButton.handleEvent(event, m_context.window);
    }

    bool LobbyScreenBase::consumeBackRequest() {
        if (!m_backRequested) {
            return false;
        }
        m_backRequested = false;
        m_context.screens.change(std::make_unique<MenuScreen>(m_context));
        return true;
    }

    void LobbyScreenBase::drawBaseShell(sf::RenderTarget& target) const {
        m_background.draw(target);
        drawText(target, m_title);
        drawText(target, m_hint);
        m_backButton.draw(target);
    }
}  // namespace Frontend
