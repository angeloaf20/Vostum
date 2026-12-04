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

		/*
		template<typename T>
		void RegisterListener(std::shared_ptr<EventListener<T>>& listener) {}

		template<typename T>
		void UnregisterListener(std::shared_ptr<EventListener<T>>& listener) {}

		void PushEvent(std::shared_ptr<IEvent> event) {}

		void Trigger(std::shared_ptr<IEvent> event) {}
		*/

	};

	using EventQueue = std::queue<std::shared_ptr<IEvent>>;
	using EventList = std::vector<std::shared_ptr<IEventListener>>;
	using EventMap = std::unordered_map<std::type_index, EventList>;

	class EventDispatcherService : public BaseService<IEventDispatcherService>
	{
	public:
		EventDispatcherService();

		template<typename T>
		void RegisterListener(const std::shared_ptr<EventListener<T>>& listener);

		template<typename T>
		void UnregisterListener(const std::shared_ptr<EventListener<T>>& listener);

		void PushEvent(std::shared_ptr<IEvent> event);

		void Trigger(std::shared_ptr<IEvent> event);

		virtual void Process() override;

	private:
		EventQueue m_eventQueue;
		EventMap m_eventListeners;
	};

	template<typename T>
	inline void EventDispatcherService::RegisterListener(const std::shared_ptr<EventListener<T>>& listener)
	{
		auto typeIndex = std::type_index(typeid(T));	

		if (m_eventListeners.find(typeIndex) == m_eventListeners.end())
		{
			std::vector<T> listeners = {};
			listeners.emplace_back(std::move(listener));
			m_eventListeners[typeIndex] = listeners;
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
}

#endif
