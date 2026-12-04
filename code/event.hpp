#ifndef EVENT_HPP
#define EVENT_HPP

#include <typeindex>

namespace ve {
	struct IEvent
	{
		virtual ~IEvent() = default;

		virtual std::type_index GetTypeIndex() const = 0;
	};

#define DEFINE_EVENT_TYPE(event)					\
	std::type_index GetTypeIndex() const override 	\
	{												\
		return std::type_index(typeid(event));		\
	}												\
	static const char* GetTypeName()				\
	{												\
		return #event;								\
	}										

	struct WindowCloseEvent : public IEvent
	{
		WindowCloseEvent()
		{
		}
	
		DEFINE_EVENT_TYPE(WindowCloseEvent)
	};	
}

#endif
