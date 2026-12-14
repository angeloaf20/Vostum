#ifndef EVENT_DISPATCHER_HPP
#define EVENT_DISPATCHER_HPP

#include <unordered_map>
#include <vector>
#include <memory>
#include <queue>
#include "event.hpp"
#include "event_listener.hpp"

namespace ve {
	using EventQueue = std::queue<std::shared_ptr<IEvent>>;
	using EventList = std::vector<std::shared_ptr<IEventListener>>;
	using EventMap = std::unordered_map<std::type_index, EventList>;

	class EventDispatcher
	{
	public:
		template<typename T>
		static void RegisterListener(std::shared_ptr<EventListener<T>> listener);

		template<typename T>
		static void UnregisterListener(const std::shared_ptr<EventListener<T>>& listener);

		template<typename T>
		static void PushEvent(std::shared_ptr<T> event);

		template<typename T>
		static void Trigger(std::shared_ptr<T> event);

		static void Process();

	private:
		EventDispatcher() = default;

		static EventQueue s_eventQueue;
		static EventMap s_eventListeners;
	};

	template<typename T>
	inline void EventDispatcher::RegisterListener(std::shared_ptr<EventListener<T>> listener)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		auto typeIndex = std::type_index(typeid(T));	

		if (s_eventListeners.find(typeIndex) == s_eventListeners.end())
		{
			s_eventListeners[typeIndex].emplace_back(std::move(listener));
		}
		else 
		{
			auto& listeners = s_eventListeners[typeIndex];
			listeners.emplace_back(listener);
		}
	}

	template<typename T>
	inline void EventDispatcher::UnregisterListener(const std::shared_ptr<EventListener<T>>& listener)
	{
		auto typeIndex = std::type_index(typeid(T));	
		if (s_eventListeners.find(typeIndex) != s_eventListeners.end())
		{
			auto& listeners = s_eventListeners[typeIndex];
			listeners.erase(listener);
		}
	}

	template<typename T>
	inline void EventDispatcher::Trigger(std::shared_ptr<T> event)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		auto typeIndex = event->GetTypeIndex();
		
		if (s_eventListeners.find(typeIndex) != s_eventListeners.end())
		{
			auto& listeners = s_eventListeners[typeIndex];
			for (auto& listener : listeners)
			{
				listener->Execute(*event);
			}
		}
	}

	template<typename T>
	inline void EventDispatcher::PushEvent(std::shared_ptr<T> event)
	{
		static_assert(std::is_base_of<IEvent, T>::value, "Event does not derive from IEvent");

		s_eventQueue.emplace(event);
	}
}

#endif
