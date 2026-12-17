#include <ui/deal_scheduler.h>

#include <algorithm>

namespace Frontend {
    float DealScheduler::takeDealDelay() {
        const float delay = m_dealQueue;
        m_dealQueue += kDealInterval;
        return delay;
    }

    void DealScheduler::scheduleReveal(int rank, int suit, float flipDuration) {
        m_pendingReveal = PendingReveal{rank, suit, m_dealQueue};
        m_dealQueue += flipDuration + kDealInterval;
    }

    void DealScheduler::update(float dt, const std::function<void(int rank, int suit)>& onReveal) {
        m_dealQueue = std::max(m_dealQueue - dt, 0.f);
        if (!m_pendingReveal) {
            return;
        }
        m_pendingReveal->delay -= dt;
        if (m_pendingReveal->delay <= 0.f) {
            const PendingReveal reveal = *m_pendingReveal;
            m_pendingReveal.reset();
            if (onReveal) {
                onReveal(reveal.rank, reveal.suit);
            }
        }
    }

    void DealScheduler::clear() {
        m_dealQueue = 0.f;
        m_pendingReveal.reset();
    }
}  // namespace Frontend
