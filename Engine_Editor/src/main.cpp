#include <iostream>
#include <memory>

#include <EngineCore/Application.h>

class MyApp : public GraphicsEngine::Application
{
    void on_update() override
    {

    }


};

int main() {
    std::cout << "Hello from Simple Engine Editor" << std::endl;
    auto myApp = std::make_unique<MyApp>();

    int returnCode = myApp->Run(1024, 768, "My first App");

    std::cin.get();

    return returnCode;
}