#pragma once
#include <memory>

namespace core { struct Time; }
namespace game { class Game; }

class App {
public:
    App();
    ~App();

    bool init();
    void run();
private:
    struct Impl;
    std::unique_ptr<Impl> p;
};
