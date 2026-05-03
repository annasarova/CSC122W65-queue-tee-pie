#include <iostream>

#include "src/hello.hpp"
#include "src/cutie.hpp"


// =========================
// Cutie classes
// =========================
class Puppy : public Cutie {
public:
  Puppy() : Cutie("Puppy", 10) {}

  std::string get_description() override {
    return "Cute Puppy";
  }

  int get_cuteness_rating() override {
    return 10;
  }
};

class Kitty : public Cutie {
public:
  Kitty() : Cutie("Kitty", 9) {}

  std::string get_description() override {
    return "Cute Kitty";
  }

  int get_cuteness_rating() override {
    return 9;
  }
};

class PygmyMarmoset: public Cutie {
public:
  PygmyMarmoset() : Cutie("PygmyMarmoset", 11) {}

  std::string get_description() override {
    return "Cute Pygmy Marmoset";
  }

  int get_cuteness_rating() override {
    return 11;
  }
};

int main() {

  // =========================
  // Queue with Cutie pointers
  // =========================
  std::cout << "=== Cutie Queue ===" << std::endl;

  QueueTees<Cutie*> cutieQueue(5);

  Puppy puppy;
  Kitty kitty;
  PygmyMarmoset marmoset;

  std::cout << "Initial size: " << cutieQueue.size() << std::endl;

  cutieQueue.enqueue(&puppy);
  cutieQueue.enqueue(&kitty);
  cutieQueue.enqueue(&marmoset);

  std::cout << "Size after enqueue: " << cutieQueue.size() << std::endl;

  std::cout << cutieQueue.dequeue()->get_description() << std::endl;
  std::cout << cutieQueue.dequeue()->get_description() << std::endl;
  std::cout << cutieQueue.dequeue()->get_description() << std::endl;


  // =========================
  // int queue
  // =========================
  std::cout << "\n=== Integer Queue ===" << std::endl;

  QueueTees<int> intQueue(3);

  intQueue.enqueue(10);
  intQueue.enqueue(20);
  intQueue.enqueue(30);

  std::cout << "Size: " << intQueue.size() << std::endl;

  std::cout << "Dequeue: " << intQueue.dequeue() << std::endl;
  std::cout << "Dequeue: " << intQueue.dequeue() << std::endl;
  std::cout << "Dequeue: " << intQueue.dequeue() << std::endl;


  // =========================
  // string queue
  // =========================
  std::cout << "\n=== String Queue ===" << std::endl;

  QueueTees<std::string> stringQueue(3);

  stringQueue.enqueue("Hello");
  stringQueue.enqueue("Queue");
  stringQueue.enqueue("World");

  std::cout << "Size: " << stringQueue.size() << std::endl;

  std::cout << "Dequeue: " << stringQueue.dequeue() << std::endl;
  std::cout << "Dequeue: " << stringQueue.dequeue() << std::endl;

  std::cout << "Size before clear: " << stringQueue.size() << std::endl;
  stringQueue.clear();
  std::cout << "Size after clear: " << stringQueue.size() << std::endl;

  return 0;
}