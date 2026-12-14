#include "deletion_queue.hpp"

namespace ve {
  void DeletionQueue::Push(DeleteFn&& fn)
  {
    m_deletors.emplace_back(fn);
  }

  void DeletionQueue::Flush()
  {
    for (auto it = m_deletors.rbegin(); it != m_deletors.rend(); it++)
    {
      (*it)();
    }

    m_deletors.clear();
  }
}
