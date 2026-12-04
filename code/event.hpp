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
	virtual std::type_index GetTypeIndex() const override 	\
	{												\
		return std::type_index(typeid(event));		\
	}												

	struct WindowCloseEvent : public IEvent
	{
		DEFINE_EVENT_TYPE(WindowCloseEvent)
	};	

	struct KeyDownEvent : public IEvent
	{
		KeyDownEvent(unsigned char key) :
			key{ key }
		{
		}

		unsigned char key;

		DEFINE_EVENT_TYPE(KeyDownEvent)
	};
}

#endif
