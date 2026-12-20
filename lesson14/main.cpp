#include "HouseBuilder.h"
#include <iostream>
#include <string>

int main()
{
    Director director;
    HouseBuilder houseBuilder;
    DocumentationBuilder documentationBuilder;

    struct Example {
        std::string name;
        HousePlan plan;
    };

    const Example examples[]{
        {"BASIC HOUSE", {false, false}},
        {"HOUSE WITH WINDOWS", {true, false}},
        {"HOUSE WITH WINDOWS AND TERRACE", {true, true}}
    };

    for (const Example& example : examples) {
        director.build(houseBuilder, example.plan);
        director.build(documentationBuilder, example.plan);
        const House house = houseBuilder.takeHouse();
        const HouseDocumentation documentation = documentationBuilder.takeDocumentation();

        std::cout << example.name << '\n';
        std::cout << "House parts:\n";
        for (const HousePart& part : house.parts) {
            std::cout << "  " << part.name << " - " << part.material << '\n';
        }

        std::cout << "Documentation:\n";
        unsigned pageNumber = 1;
        for (const DocumentationPage& page : documentation.pages) {
            std::cout << "  Page " << pageNumber << ". " << page.title
                      << ": " << page.description << '\n';
            ++pageNumber;
        }
        std::cout << '\n';
    }

    return 0;
}
