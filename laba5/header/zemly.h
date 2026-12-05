#pragma once

class Terrain
{
public:
    virtual char symbol() const = 0;
    virtual ~Terrain() = default;
};

class Sea : public Terrain
{
public:
    char symbol() const override
    {
        return '~';
    }
};

class Desert : public Terrain
{
public:
    char symbol() const override
    {
        return ':';
    }
};

class Plain : public Terrain
{
public:
    char symbol() const override
    {
        return '.';
    }
};

class Forest : public Terrain
{
public:
    char symbol() const override
    {
        return 'F';
    }
};

class Mountain : public Terrain
{
public:
    char symbol() const override
    {
        return '^';
    }
};

const Terrain& getTerrain(double value);