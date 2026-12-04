#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "service.hpp"
#include <memory>
#include <map>
#include <mutex>

namespace ve {
	class Engine{
	public:
		Engine();
		~Engine();

		int Run();

		template<typename T>
		void RegisterService(std::shared_ptr<T> service);

		template<typename T>
		void UnregisterService();

		template<typename T>
		std::shared_ptr<T> GetService();

	private:
		bool InitSubsystems();

		std::map<std::type_index, std::shared_ptr<IService>> m_services;
		mutable std::mutex m_mutex;
		bool m_running = true;
	};

	template<typename T>
	void Engine::RegisterService(std::shared_ptr<T> service)
	{
		static_assert(std::is_base_of<IService, T>::value, "T must inherit from IService");

		std::lock_guard<std::mutex> lock(m_mutex);
		std::type_index typeIndex = service->GetTypeIndex();

		if (m_services.find(typeIndex) == m_services.end()) {
			m_services.emplace(typeIndex, service);
		} 
	}

	template<typename T>
	void Engine::UnregisterService()
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		auto typeIndex = std::type_index(typeid(T));

		if (m_services.find(typeIndex) != m_services.end()) {
			m_services.erase(typeIndex);
		}
	}

	template<typename T>
	std::shared_ptr<T> Engine::GetService()
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		auto typeIndex = std::type_index(typeid(T));
		auto it = m_services.find(typeIndex);

		if (it == m_services.end()) {
			return nullptr;
		}

		return std::static_pointer_cast<T>(it->second);
	}
}



#endif
