#pragma once

#include "hzpch.h"

#include "Hazel/Core.h"



namespace Hazel {

	enum class EventType {
		None=0,
		WindowClose,WindowResize,WindowFocus,WIndowLostFocus,WindowMoved,
		AppTick,AppUpdate,AppRender,
		KeyPressed, KeypressDown, KeyReleased,KeyTyped,
		MouseButtonPressed,MouseBottonReleased,MouseMoved,MouseScrolled
	};


	enum  EventCatgory
	{
		None = 0,
		EventCategoryApplication = BIT(0),
		EventCategoryInput = BIT(1),
		EventCategortKeyboard = BIT(2),
		EventCategoryMouse = BIT(3),
		EventCategoryMouseButton = BIT(4),
	};


#define EVENT_CLASS_TYPE(type) static EventType GetStaticType(){ return EventType::##type; } \
		virtual EventType GetEventType() const override{	return GetStaticType();	} \
		virtual const  char* GetName() const override{	return #type;	}


#define EVENT_CLASS_CATEGORY(category) virtual int GetCategoryFlags()const override { return category; }

	//事件类
class HAZEL_API Event
	{
		friend class EventDispatcher;

	public:

		bool Handled = false;

		//用于重写的方法
		virtual	EventType GetEventType()const = 0;
		virtual const char* GetName()const = 0;
		virtual int GetCategoryFlags()const = 0;
		virtual std::string ToString() const { return GetName(); }

		//是否是否 当前类
		inline bool IsInCategory(EventCatgory category) {
			return GetCategoryFlags() & category;
		}


};

	//事件分发器
	class EventDispatcher
	{
		template<typename T>
		using EventFn = std::function<bool(T&)>;
	public:
		EventDispatcher(Event& event) :
			m_Event(event) {};

		template<typename T>
		bool Dispatch(EventFn<T> func) {
			if (m_Event.GetEventType() == T::GetStaticType()) {
				m_Event.Handled = func(*(T*)&m_Event);
				return true;
			}
			return false;
		}


	private:
		Event& m_Event;

	};

	inline std::ostream& operator<<(std::ostream& os, const Event& e) {
		
		return os << e.ToString();

	}



	inline std::string format_as(const Event& e)
	{
		return e.ToString();
	}

}