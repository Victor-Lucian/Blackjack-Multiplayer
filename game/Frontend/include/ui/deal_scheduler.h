#pragma once

#include <functional>
#include <optional>

namespace Frontend {
    // Programează în timp împărțirea cărților și întoarcerea cărții ascunse a dealerului,
    // astfel încât cărțile cerute în același frame să plece pe rând din pachet.
    class DealScheduler {
       public:
        static constexpr float kDealInterval = 0.25f;

        // Întârzierea pentru următoarea carte și avansarea cozii.
        float takeDealDelay();

        // Programează întoarcerea cărții ascunse după cărțile deja aflate în coadă.
        void scheduleReveal(int rank, int suit, float flipDuration);

        // Avansează timerele și apelează `onReveal` când cartea ascunsă trebuie întoarsă.
        void update(float dt, const std::function<void(int rank, int suit)>& onReveal);

        void clear();

        bool hasPendingReveal() const { return m_pendingReveal.has_value(); }
        bool isBusy() const { return m_dealQueue > 0.f || m_pendingReveal.has_value(); }

       private:
        struct PendingReveal {
            int rank;
            int suit;
            float delay;
        };

        float m_dealQueue = 0.f;
        std::optional<PendingReveal> m_pendingReveal;
    };
}  // namespace Frontend
