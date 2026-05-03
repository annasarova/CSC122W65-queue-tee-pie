#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/hello.hpp"
#include "../src/cutie.hpp"

// =========================
// Cutie implementations for testing
// =========================
class Puppy : public Cutie {
public:
    Puppy() : Cutie("Puppy", 10) {}

    std::string get_description() override {
        return "Puppy";
    }

    int get_cuteness_rating() override {
        return 10;
    }
};

class Kitty : public Cutie {
public:
    Kitty() : Cutie("Kitty", 9) {}

    std::string get_description() override {
        return "Kitty";
    }

    int get_cuteness_rating() override {
        return 9;
    }
};

class PygmyMarmoset : public Cutie {
public:
    PygmyMarmoset() : Cutie("Marmoset", 11) {}

    std::string get_description() override {
        return "Marmoset";
    }

    int get_cuteness_rating() override {
        return 11;
    }
};

// =========================
// SIZE TEST
// =========================
TEST_CASE("Queue size updates correctly") {
    QueueTees<Cutie*> queue(5);

    Puppy puppy;
    Kitty kitty;

    REQUIRE(queue.size() == 0);

    queue.enqueue(&puppy);
    queue.enqueue(&kitty);

    REQUIRE(queue.size() == 2);
}

// =========================
// FIFO ORDER TEST
// =========================
TEST_CASE("Queue follows FIFO order") {
    QueueTees<Cutie*> queue(5);

    Puppy puppy;
    Kitty kitty;
    PygmyMarmoset marmoset;

    queue.enqueue(&puppy);
    queue.enqueue(&kitty);
    queue.enqueue(&marmoset);

    REQUIRE(queue.dequeue()->get_description() == "Puppy");
    REQUIRE(queue.dequeue()->get_description() == "Kitty");
    REQUIRE(queue.dequeue()->get_description() == "Marmoset");
}

// =========================
// PEEK TEST
// =========================
TEST_CASE("Queue does not lose order with operations") {
    QueueTees<Cutie*> queue(5);

    Puppy puppy;
    Kitty kitty;

    queue.enqueue(&puppy);
    queue.enqueue(&kitty);

    REQUIRE(queue.dequeue()->get_description() == "Puppy");
    REQUIRE(queue.size() == 1);
}

// =========================
// OVERFLOW TEST
// =========================
TEST_CASE("Queue does not exceed capacity") {
    QueueTees<Cutie*> queue(2);

    Puppy puppy;
    Kitty kitty;
    PygmyMarmoset marmoset;

    queue.enqueue(&puppy);
    queue.enqueue(&kitty);
    queue.enqueue(&marmoset); // should fail

    REQUIRE(queue.size() == 2);
}

// =========================
// UNDERFLOW TEST
// =========================
TEST_CASE("Dequeue on empty queue returns default value") {
    QueueTees<int> queue(2);

    REQUIRE(queue.size() == 0);

    int value = queue.dequeue();

    REQUIRE(value == 0);
    REQUIRE(queue.size() == 0);
}

// =========================
// CLEAR TEST
// =========================
TEST_CASE("Clear empties the queue") {
    QueueTees<int> queue(3);

    queue.enqueue(1);
    queue.enqueue(2);

    REQUIRE(queue.size() == 2);

    queue.clear();

    REQUIRE(queue.size() == 0);
}
