#pragma once

#include <memory>

class CellState {
public:
    virtual ~CellState() = default;
    virtual bool isAlive() const = 0;
    virtual bool isObstacle() const = 0;
    virtual char symbol() const = 0;
};

using StatePtr = std::shared_ptr<const CellState>;

class AliveState : public CellState {
public:
    bool isAlive() const override { return true; }
    bool isObstacle() const override { return false; }
    char symbol() const override { return '1'; }
};

class DeadState : public CellState {
public:
    bool isAlive() const override { return false; }
    bool isObstacle() const override { return false; }
    char symbol() const override { return '0'; }
};

class ObstacleState : public CellState {
public:
    explicit ObstacleState(bool alive) : alive_(alive) {}
    bool isAlive() const override { return alive_; }
    bool isObstacle() const override { return true; }
    char symbol() const override { return alive_ ? '2' : '3'; }

private:
    bool alive_;
};
