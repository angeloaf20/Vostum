#ifndef EVENT_HPP
#define EVENT_HPP

#include "service.hpp"
#include <unordered_map>
#include <vector>
#include <functional>

namespace ve {
	struct IEvent
	{
	public:
		virtual ~IEvent() = default;

		virtual std::type_index GetTypeIndex() const = 0;
	};

	class EventListener
	{
	public:
		EventListener();
		~EventListener();

	private:
		std::type_index m_eventType;
		std::function<void(std::shared_ptr<IEvent> event)> m_callback;
	};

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
		void RegisterEvent(std::shared_ptr<T> event);

	private:
		std::unordered_map<std::type_index, std::vector<EventListener>> m_eventHandlers;
	};
}

#endif