#ifndef SERVICE_HPP
#define SERVICE_HPP

#include <typeindex>

namespace ve {
	class IService {
	public:
		virtual ~IService() = default;

		virtual std::type_index GetTypeIndex() const = 0;
	};

	template<typename T>
	class BaseService : public T {
	public:
		std::type_index GetTypeIndex() const override {
			return std::type_index(typeid(T));
		}
	};
}

#endif
