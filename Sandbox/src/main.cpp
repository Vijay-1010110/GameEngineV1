#include <Application.h>
#include <iostream>

class Sandbox : public MyEngine::Application {
public:
    Sandbox() {
        std::cout << "Sandbox Initialized!" << std::endl;
    }

    ~Sandbox() {
        std::cout << "Sandbox Shutdown!" << std::endl;
    }
};

MyEngine::Application* MyEngine::CreateApplication() {
    return new Sandbox();
}

int main() {
    auto app = MyEngine::CreateApplication();
    app->Run();
    delete app;
    return 0;
}