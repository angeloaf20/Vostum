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

	using EventQueue = std::queue<std::shared_ptr<IEvent>>;
	using EventList = std::vector<std::shared_ptr<IEventListener>>;
	using EventMap = std::unordered_map<std::type_index, EventList>;

	class EventDispatcherService : public BaseService<IEventDispatcherService>
	{
	public:
		EventDispatcherService();

		template<typename T>
		void RegisterListener(std::shared_ptr<EventListener<T>> listener);

		template<typename T>
		void UnregisterListener(const std::shared_ptr<EventListener<T>>& listener);

		template<typename T>
		void PushEvent(std::shared_ptr<T> event);

		template<typename T>
		void Trigger(std::shared_ptr<T> event);

		virtual void Process() override;

	private:
		EventQueue m_eventQueue;
		EventMap m_eventListeners;
	};

	template<typename T>
	inline void EventDispatcherService::RegisterListener(std::shared_ptr<EventListener<T>> listener)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		auto typeIndex = std::type_index(typeid(T));	

		if (m_eventListeners.find(typeIndex) == m_eventListeners.end())
		{
			m_eventListeners[typeIndex].emplace_back(std::move(listener));
		}
		else 
		{
			auto listeners = m_eventListeners[typeIndex];
			listeners.emplace_back(listener);
		}
	}

	template<typename T>
	inline void EventDispatcherService::UnregisterListener(const std::shared_ptr<EventListener<T>>& listener)
	{
		auto typeIndex = std::type_index(typeid(T));	
		if (m_eventListeners.find(typeIndex) != m_eventListeners.end()) 
		{
			auto listeners = m_eventListeners[typeIndex];	
			listeners.erase(listener);
		}
	}

	template<typename T>
	inline void EventDispatcherService::Trigger(std::shared_ptr<T> event)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		auto typeIndex = event->GetTypeIndex();
		
		if (m_eventListeners.find(typeIndex) != m_eventListeners.end())
		{
			auto listeners = m_eventListeners[typeIndex];
			for (auto& listener : listeners)
			{
				listener->Execute(*event);
			}
		}
	}

	template<typename T>
	inline void EventDispatcherService::PushEvent(std::shared_ptr<T> event)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		m_eventQueue.emplace(event);
	}
}

#endif
