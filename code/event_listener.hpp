#ifndef EVENT_LISTENER_HPP
#define EVENT_LISTENER_HPP

#include <functional>
#include "event.hpp"

namespace ve {
	template<typename EventType>
	using EventCallback = std::function<void(const EventType& event)>;

	class IEventListener
	{
	public:
		void Execute(const IEvent& event)
		{
			Call(event);
		}

		virtual std::type_index GetTypeIndex() = 0;

	private:
		virtual void Call(const IEvent& event) = 0;
	};


	template<typename EventType>
	class EventListener : public IEventListener
	{
	public:
		explicit EventListener(const EventCallback<EventType>& callback) :
			m_callback{ callback }
		{
		}

	private:
		virtual void Call(const IEvent& event) override
		{
			if (event.GetTypeIndex() == std::type_index(typeid(EventType)))
			{
				m_callback(event);	
			}
		}

		EventCallback<EventType> m_callback;
	};
}

#endif
