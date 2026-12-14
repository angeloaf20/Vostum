#ifndef DELETION_QUEUE_HPP
#define DELETION_QUEUE_HPP

#include <functional>
#include <deque>

namespace ve {
  class DeletionQueue
  {
    using DeleteFn = std::function<void()>;

  public:
    DeletionQueue() = default;

    void Push(DeleteFn&& fn);
    void Flush();

  private:
    std::deque<DeleteFn> m_deletors{};
  };
}

#endif
