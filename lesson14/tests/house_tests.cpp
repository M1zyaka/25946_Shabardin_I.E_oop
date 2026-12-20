#include "HouseBuilder.h"
#include <gtest/gtest.h>
#include <cstddef>
#include <string>

TEST(HouseBuilderTest, BasicHouseHasTheThreeRequiredParts)
{
    Director director;
    HouseBuilder builder;
    director.build(builder, {false, false});
    const House house = builder.takeHouse();

    ASSERT_EQ(house.parts.size(), 3U);
    EXPECT_EQ(house.parts[0].name, "Floor");
    EXPECT_EQ(house.parts[1].name, "Walls");
    EXPECT_EQ(house.parts[2].name, "Roof");
}

TEST(DocumentationBuilderTest, WindowPlanHasAPageForWindows)
{
    Director director;
    DocumentationBuilder builder;
    director.build(builder, {true, false});
    const HouseDocumentation documentation = builder.takeDocumentation();

    ASSERT_EQ(documentation.pages.size(), 4U);
    EXPECT_EQ(documentation.pages[0].title, "Floor");
    EXPECT_EQ(documentation.pages[1].title, "Walls");
    EXPECT_EQ(documentation.pages[2].title, "Roof");
    EXPECT_EQ(documentation.pages[3].title, "Windows");
    EXPECT_NE(documentation.pages[3].description.find("daylight"), std::string::npos);
}

TEST(HouseBuilderTest, FullPlanDocumentsEveryPartInOrder)
{
    Director director;
    HouseBuilder houseBuilder;
    DocumentationBuilder documentationBuilder;
    const HousePlan plan{true, true};

    director.build(houseBuilder, plan);
    director.build(documentationBuilder, plan);
    const House house = houseBuilder.takeHouse();
    const HouseDocumentation documentation = documentationBuilder.takeDocumentation();

    ASSERT_EQ(house.parts.size(), 5U);
    ASSERT_EQ(documentation.pages.size(), house.parts.size());
    EXPECT_EQ(house.parts[3].name, "Windows");
    EXPECT_EQ(house.parts[4].name, "Terrace");

    for (std::size_t i = 0; i < house.parts.size(); ++i) {
        EXPECT_EQ(documentation.pages[i].title, house.parts[i].name);
        EXPECT_NE(documentation.pages[i].description.find(house.parts[i].material),
                  std::string::npos);
    }
}

TEST(HouseBuilderTest, TakingProductsResetsBuildersForTheNextPlan)
{
    Director director;
    HouseBuilder houseBuilder;
    DocumentationBuilder documentationBuilder;

    director.build(houseBuilder, {true, true});
    director.build(documentationBuilder, {true, true});
    const House fullHouse = houseBuilder.takeHouse();
    const HouseDocumentation fullDocumentation = documentationBuilder.takeDocumentation();

    director.build(houseBuilder, {false, false});
    director.build(documentationBuilder, {false, false});
    const House basicHouse = houseBuilder.takeHouse();
    const HouseDocumentation basicDocumentation = documentationBuilder.takeDocumentation();

    EXPECT_EQ(fullHouse.parts.size(), 5U);
    EXPECT_EQ(fullDocumentation.pages.size(), 5U);
    EXPECT_EQ(basicHouse.parts.size(), 3U);
    EXPECT_EQ(basicDocumentation.pages.size(), 3U);
}
