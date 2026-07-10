#pragma once

#include "Core.h"


#include "Hazel/LayerStack.h"
#include "Window.h"
#include "Hazel/Event/Event.h"
#include "Hazel/Event/ApplicationEvent.h"



namespace Hazel {

	class  HAZEL_API Application {
	public:
		Application();
		virtual ~Application();

		void Run();
		  

		void OnEvent(Event& e);

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

		inline static Application& Get() { return *s_Instance; };
		inline Window& GetWindow() { return *m_Window; }
	private:
		bool OnWindowClose(WindowCloseEvent& e);
		std::unique_ptr<Window> m_Window;
		bool m_Running = true;

		LayerStack m_LayerStack;

	private:
		static Application* s_Instance;
	};

	//（工厂模式）创建客户端
	Application* CreateApplication();

};

