#include "HouseBuilder.h"
#include <utility>

void Builder::buildFloor()
{
    addPart("Floor", "wood panels", "The floor panels form the base of the living area.");
}

void Builder::buildWalls()
{
    addPart("Walls", "insulated frame panels", "The frame panels enclose the living area.");
}

void Builder::buildRoof()
{
    addPart("Roof", "metal sheets", "The roof covers the house and sheds rainwater.");
}

void Builder::buildWindows()
{
    addPart("Windows", "double-glazed units", "The windows bring daylight into the house.");
}

void Builder::buildTerrace()
{
    addPart("Terrace", "decking boards", "The terrace adds an outdoor area next to the house.");
}

void HouseBuilder::addPart(const std::string& name, const std::string& material,
                           const std::string&)
{
    house.parts.push_back({name, material});
}

House HouseBuilder::takeHouse()
{
    // После выдачи дома следующая сборка начинается с пустого продукта.
    return std::exchange(house, House{});
}

void DocumentationBuilder::addPart(const std::string& name, const std::string& material,
                                   const std::string& description)
{
    documentation.pages.push_back({name, "Material: " + material + ". " + description});
}

HouseDocumentation DocumentationBuilder::takeDocumentation()
{
    return std::exchange(documentation, HouseDocumentation{});
}

void Director::build(Builder& builder, const HousePlan& plan) const
{
    builder.buildFloor();
    builder.buildWalls();
    builder.buildRoof();

    if (plan.windows) {
        builder.buildWindows();
    }
    if (plan.terrace) {
        builder.buildTerrace();
    }
}
