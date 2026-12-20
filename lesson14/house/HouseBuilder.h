#pragma once

#include <string>
#include <vector>

struct HousePart {
    std::string name;
    std::string material;
};

struct House {
    std::vector<HousePart> parts;
};

struct DocumentationPage {
    std::string title;
    std::string description;
};

struct HouseDocumentation {
    std::vector<DocumentationPage> pages;
};

class Builder {
public:
    virtual ~Builder() = default;

    void buildFloor();
    void buildWalls();
    void buildRoof();
    void buildWindows();
    void buildTerrace();

protected:
    // Один строитель добавляет элемент в дом, другой пишет страницу о нём.
    virtual void addPart(const std::string& name, const std::string& material,
                         const std::string& description) = 0;
};

class HouseBuilder : public Builder {
private:
    House house;

    void addPart(const std::string& name, const std::string& material,
                 const std::string& description) override;

public:
    House takeHouse();
};

class DocumentationBuilder : public Builder {
private:
    HouseDocumentation documentation;

    void addPart(const std::string& name, const std::string& material,
                 const std::string& description) override;

public:
    HouseDocumentation takeDocumentation();
};

struct HousePlan {
    bool windows;
    bool terrace;
};

class Director {
public:
    void build(Builder& builder, const HousePlan& plan) const;
};
