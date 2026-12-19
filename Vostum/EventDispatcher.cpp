#include "stdafx.h"
#include "EventDispatcher.h"

namespace ve {
	EventQueue EventDispatcher::s_eventQueue = {};
	EventMap EventDispatcher::s_eventListeners = {};

	void EventDispatcher::Process()
	{
		while (!s_eventQueue.empty())
		{
			auto& event = s_eventQueue.front();
			auto typeIndex = event->GetTypeIndex();
			if (s_eventListeners.find(typeIndex) != s_eventListeners.end())
			{
				auto& listeners = s_eventListeners[typeIndex];
				for (auto& listener : listeners)
				{
					listener->Execute(*event);
				}
			}

			s_eventQueue.pop();
		}
	}
}