#pragma once

namespace ve {
	enum class Key;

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

	struct WindowMinimizeEvent : public IEvent
	{
		DEFINE_EVENT_TYPE(WindowMinimizeEvent)
	};

	struct WindowResizeEvent : public IEvent
	{
		WindowResizeEvent(int width, int height, bool fullscreen) :
			width{ width },
			height{ height },
			fullscreen{ fullscreen }
		{
		}

		int width, height;
		bool fullscreen;

		DEFINE_EVENT_TYPE(WindowResizeEvent)
	};

	struct KeyEvent : public IEvent
	{
		KeyEvent(Key key, bool down) :
			key{ key },
			down{ down }
		{
		}

		Key key;
		bool down;

		DEFINE_EVENT_TYPE(KeyEvent)
	};

	struct MouseButtonEvent : public IEvent
	{
		MouseButtonEvent(int button, bool down) :
			button{ button },
			down{ down }
		{
		}

		int button;
		bool down;

		DEFINE_EVENT_TYPE(MouseButtonEvent)
	};

	struct MouseMoveEvent : public IEvent
	{
		MouseMoveEvent(float x, float y, float relX, float relY) :
			x{ x },
			y{ y },
			relX{ relX },
			relY{ relY }
		{
		}

		float x, y;
		float relX, relY;

		DEFINE_EVENT_TYPE(MouseMoveEvent)
	};

	struct MouseWheelEvent : public IEvent
	{
		MouseWheelEvent(float amount) :
			amount{ amount }
		{
		}

		float amount;

		DEFINE_EVENT_TYPE(MouseWheelEvent)
	};
}

