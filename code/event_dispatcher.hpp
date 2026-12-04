#ifndef EVENT_DISPATCHER_HPP
#define EVENT_DISPATCHER_HPP

#include <unordered_map>
#include <vector>
#include <memory>
#include <queue>
#include "service.hpp"
#include "event.hpp"
#include "event_listener.hpp"

namespace ve {
	class IEventDispatcherService : public IService
	{
	public:
		virtual void Process() = 0;
	};

	class EventDispatcherService : public BaseService<IEventDispatcherService>
	{
	public:
		EventDispatcherService();

		template<typename T>
		void RegisterListener(std::shared_ptr<EventListener<T>>& listener);

		template<typename T>
		void UnregisterListener(std::shared_ptr<EventListener<T>>& listener);

		void PushEvent(std::shared_ptr<IEvent> event);

		void Trigger(std::shared_ptr<IEvent> event);

		virtual void Process() override;

	private:
		std::queue<std::shared_ptr<IEvent>> m_eventQueue;
		std::unordered_map<std::type_index, std::vector<std::shared_ptr<IEventListener>>> m_eventListeners;
	};

	template<typename T>
	inline void EventDispatcherService::RegisterListener(std::shared_ptr<EventListener<T>>& listener)
	{
	}

	template<typename T>
	inline void EventDispatcherService::UnregisterListener(std::shared_ptr<EventListener<T>>& listener)
	{
	}
}

#endif
