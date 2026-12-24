// All right preserved

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <thread>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <queue>


class RoundedRectangleShape : public sf::ConvexShape {
public:
    RoundedRectangleShape(sf::Vector2f size, float radius, unsigned int cornerPoints = 12)
    {
        radius = std::clamp(radius, 0.f, std::min(size.x, size.y) / 2.f);

        setPointCount((cornerPoints + 1) * 4);

        const float PI = 3.14159265f;

        sf::Vector2f centres[4] = {
            { size.x - radius, radius },
            { size.x - radius, size.y - radius },
            { radius, size.y - radius },
            { radius, radius }
        };

        float startAngles[4] = {
            -90.f, 0.f, 90.f, 180.f
        };

        int index = 0;

        for (int corner = 0; corner < 4; corner++) {
            for (unsigned int i = 0; i <= cornerPoints; i++) {
                float angle = (startAngles[corner] + 90.f * static_cast<float>(i) / cornerPoints) * PI / 180.f;

                float x = centres[corner].x + radius * std::cos(angle);
                float y = centres[corner].y + radius * std::sin(angle);

                setPoint(index++, { x, y });
            }
        }
    }
};

struct Tree {
    int id;
    sf::Sprite sprite;
    int health = 50;
    int ObjectID = 1;
    bool isHit = false;
    sf::Clock hitClock;

    Tree(int id, const sf::Texture& texture, sf::Vector2f position)
        : id(id), sprite(texture) {
        sprite.setPosition(position);
        sprite.setScale({ 2.f,2.f });
    }

};

struct Stone {
    int id;
    sf::Sprite sprite;
    int health = 10;
    int ObjectID = 2;
    bool isHit = false;
    sf::Clock hitClock;

    Stone(int id, const sf::Texture& texture, sf::Vector2f position)
        : id(id), sprite(texture) {
        sprite.setPosition(position);
    }
};

struct Stick {
    int id;
    sf::Sprite sprite;
    int health = 5;
    int ObjectID = 3;
    bool isHit = false;
    sf::Clock hitClock;

    Stick(int id, const sf::Texture& texture, sf::Vector2f position)
        :id(id), sprite(texture) {
        sprite.setPosition(position);
    }
};

struct Apple {
    int id;
    sf::Sprite sprite;
    int health = 5;
    int ObjectID = 4;
    bool isHit = false;
    sf::Clock hitClock;

    Apple(int id, const sf::Texture& texture, sf::Vector2f position)
        :id(id), sprite(texture) {
        sprite.setPosition(position);
    }
};

struct collectedObject {
    int OwnID = 0;
    int TypeID = 0;
};

struct Inventory {
    int TypeID;
    int addAmount;
    int TotalAmount;
    int weight;
};

struct renderObject {
    float y;
    sf::Sprite* sprite;
};

int main()
{

    sf::RenderWindow window(
        sf::VideoMode({ 1400, 800 }),
        "Tiny World"
    );


    // object texture
    sf::Texture GrassTexture;
    sf::Texture PlayerTexture;
    sf::Texture TreeTexture;
    sf::Texture StoneTexture;
    sf::Texture StickTexture;

    //item texture
    sf::Texture AppleTexture;
    sf::Texture LogTexture;
    sf::Texture WoodTexture;
    sf::Texture smallTreeTexture;

    //front
    sf::Font font;

    if (!GrassTexture.loadFromFile("accest/grass(V1).png")) {
        std::cout << "Failed to load grass texture!!!!!";
        return -1;
    }
    if (!PlayerTexture.loadFromFile("accest/player(V1).png")) {
        std::cout << "Failed to load Player texture!!!!!";
        return -1;
    }
    if (!TreeTexture.loadFromFile("accest/tree(V1).png")) {
        std::cout << "Failed to load Tree texture!!!!";
        return -1;
    }
    if (!StoneTexture.loadFromFile("accest/stone(V1).png")) {
        std::cout << "Failed to load Stone texture!!!!!";
        return -1;
    }
    if (!StickTexture.loadFromFile("accest/Stick(V1).png")) {
        std::cout << "Failed to load Stick texture!!!!!";
        return -1;
    }
    if (!AppleTexture.loadFromFile("accest/apple(V1).png")) {
        std::cout << "Failed to load Apple Texture!!!!!!!!!";
        return -1;
    }
    if (!LogTexture.loadFromFile("accest/log(V1).png")) {
        std::cout << "Failed to load Log Texture!!!";
        return -1;
    }
    if (!WoodTexture.loadFromFile("accest/plant(V1).png")) {
        std::cout << "Failed to load Plant Texture!!!";
        return -1;
    }
    if (!smallTreeTexture.loadFromFile("accest/smalltree(V1).png")) {
        std::cout << "Failed to load smallTree texture";
        return -1;
    }
    if (!font.openFromFile("accest/arial.ttf")) {
        std::cout << "failed to load Font!!!!";
        return -3;
    }

    sf::Sprite grass(GrassTexture);

    //Object list
    std::vector<Tree> trees;
    std::vector<Stone> stones;
    std::vector<Stick> sticks;
    std::vector<Apple> apples;


    std::random_device rd;
    std::mt19937 gen(rd());

    //player drawing range
    auto playersize = PlayerTexture.getSize();
    std::uniform_int_distribution<int> Playerrandomx(0 + playersize.x, 1400 - playersize.y);
    std::uniform_int_distribution<int> Playerrandomy(0 + playersize.x, 800 - playersize.y);
    std::cout << playersize.x << std::endl;;

    //tree drawing range
    std::uniform_int_distribution<int> Treerandomx(48, 1352);
    std::uniform_int_distribution<int> Treerandomy(128, 770);

    //stone drawing range
    auto stonesize = StoneTexture.getSize();
    std::uniform_int_distribution<int> Stonerandomx(0 + stonesize.x, 1400 - stonesize.x);
    std::uniform_int_distribution<int> Stonerandomy(0 + stonesize.y, 800 - stonesize.y);

    //stick drawing range
    auto sticksize = StickTexture.getSize();
    std::uniform_int_distribution<int> Stickrandomx(0 + sticksize.x, 1400 - sticksize.x);
    std::uniform_int_distribution<int> Stickrandomy(0 + sticksize.y, 800 - sticksize.y);

    //apple drawing range
    auto applesize = AppleTexture.getSize();
    std::uniform_int_distribution<int> Applerandomx(0 + applesize.x, 1400 - applesize.x);
    std::uniform_int_distribution<int> Applerandomy(0 + applesize.y, 800 - applesize.y);

    //drawing player
    sf::Sprite player(PlayerTexture);
    player.setOrigin({ playersize.x / 2.f,static_cast<float>(playersize.y) });
    float Playerx = static_cast<float>(Playerrandomx(gen));
    float Playery = static_cast<float>(Playerrandomy(gen));
    player.setPosition({ Playerx,Playery });
    player.setScale({ 1.5f,1.5f });

    //pick up range
    sf::CircleShape PickUpCircle(70.f);
    PickUpCircle.setPosition({ Playerx,Playery });
    PickUpCircle.setFillColor(sf::Color(244, 201, 93, 45));
    PickUpCircle.setOutlineColor(sf::Color(244, 201, 93, 160));
    PickUpCircle.setOutlineThickness(2.f);
    PickUpCircle.setOrigin({ 70.f,86.f });

    //selected object
    std::uniform_int_distribution<int> TreeDropAmount(4, 6);
    std::uniform_int_distribution<int> StoneDropAmount(1, 3);
    std::uniform_int_distribution<int> StickDropAmount(1, 3);
    std::uniform_int_distribution<int> AppleDropAmount(1, 6);
    std::uniform_int_distribution<int> SmallTreeDropAmount(1, 4);

    //energy bar
    float MaxEnergy = 100.f;
    float CurrentEnergy = 100.f;
    bool NoEnergy = false;
    float EnergyProgress = CurrentEnergy / MaxEnergy;
    RoundedRectangleShape EnergyBarBackground({ 300.f, 15.f },15.f);
    EnergyBarBackground.setFillColor(sf::Color(45, 45, 45));
    EnergyBarBackground.setPosition({ 20.f, 20.f });
    EnergyBarBackground.setOutlineColor(sf::Color::Black);
    EnergyBarBackground.setOutlineThickness(2.f);

    //energy value
    RoundedRectangleShape EnergyBar({ 300.f, 15.f },15.f);
    EnergyBar.setFillColor(sf::Color(80, 200, 130));
    EnergyBar.setPosition({ 20.f, 20.f });

    //energy regenerate
    sf::Clock standingClock;
    sf::Vector2f LastPlayerPosition = player.getPosition();
    bool PlayerStanding = false;

    //pop down thing
    bool PopupShow = false;
    std::queue<std::string> PopupQueue;
    sf::Clock PopupClock;
    bool PopupWaiting = false;
    float PopupSpeedin = 2.f;
    float PopupSpeedout = 5.f;
    RoundedRectangleShape Popup({ 350.f, 90.f }, 15.f);
    Popup.setPosition({ 1030.f, -90.f });
    Popup.setFillColor(sf::Color(35, 43, 38, 230));
    Popup.setOutlineThickness(4.f);
    Popup.setOutlineColor(sf::Color(120, 140, 120));

    //pop down thing content
    sf::Text PopupContent(font);
    PopupContent.setCharacterSize(26);
    PopupContent.setPosition({ 1100.f,-60.f });
    PopupContent.setOrigin({ PopupContent.getLocalBounds().size.x / 2.f,PopupContent.getLocalBounds().size.y / 2.f });
    PopupContent.setFillColor(sf::Color::White);

    //Object popup name
    bool objectPopupShow = false;
    sf::Clock ObjectPopupClock;
    bool ObjectPopupWaiting = false;
    bool ObjectPopupMoving = false;
    int objecttype = 0;
    int keeptype = 0;
    RoundedRectangleShape ObjectPopup({ 700.f,100.f }, 15.f);
    ObjectPopup.setPosition({ 350.f,-100.f });
    ObjectPopup.setFillColor(sf::Color(35, 43, 38, 230));
    ObjectPopup.setOutlineThickness(4.f);
    ObjectPopup.setOutlineColor(sf::Color(120, 140, 120));

    //Object popup tree
    sf::Sprite ObjectPopupTree(TreeTexture);
    ObjectPopupTree.setPosition({ 380.f,-95.f });
    ObjectPopupTree.setScale({ 1.4f,1.4f });

    //Object popup stone
    sf::Sprite ObjectPopupStone(StoneTexture);
    ObjectPopupStone.setPosition({ 380.f,-110.f });
    ObjectPopupStone.setScale({ 3.f,3.f });

    //Object popup stick 
    sf::Sprite ObjectPopupStick(StickTexture);
    ObjectPopupStick.setPosition({ 380.f,-110.f });
    ObjectPopupStick.setScale({ 3.f,3.f });

    //Object popup apple
    sf::Sprite ObjectPopupApple(AppleTexture);
    ObjectPopupApple.setPosition({ 380.f,-110.f });
    ObjectPopupApple.setScale({ 3.f,3.f });

    //Object popup content
    sf::Text ObjectPopupContent(font);
    ObjectPopupContent.setCharacterSize(30);
    ObjectPopupContent.setPosition({ 500.f,-70.f });
    ObjectPopupContent.setOrigin({ ObjectPopupContent.getLocalBounds().size.x / 2.f ,ObjectPopupContent.getLocalBounds().size.y / 2.f });
    ObjectPopupContent.setFillColor(sf::Color::White);


    //Object popup content item
    sf::Text ObjectPopupItem(font);
    ObjectPopupItem.setCharacterSize(20);
    ObjectPopupItem.setPosition({ 800.f,-90.f });
    ObjectPopupItem.setOrigin({ ObjectPopupItem.getLocalBounds().size.x / 2.f,ObjectPopupItem.getLocalBounds().size.y / 2.f });
    ObjectPopupItem.setString("collect item");
    ObjectPopupItem.setFillColor(sf::Color::White);

    //Object popup content tree object
    //log
    sf::Sprite ObjectPopupTreeLog(LogTexture);
    ObjectPopupTreeLog.setPosition({ 750.f,-40.f });
    ObjectPopupTreeLog.setScale({ 1.5f,1.5f });
    auto ObjectPopupTreeLogsize = LogTexture.getSize();
    ObjectPopupTreeLog.setOrigin({ ObjectPopupTreeLogsize.x / 2.f,ObjectPopupTreeLogsize.y / 2.f });

    //apple
    sf::Sprite ObjectPopupTreeApple(AppleTexture);
    ObjectPopupTreeApple.setPosition({ 850.f,-40.f });
    ObjectPopupTreeApple.setScale({ 1.5f,1.5f });
    auto ObjectPopupTreeApplesize = AppleTexture.getSize();
    ObjectPopupTreeApple.setOrigin({ ObjectPopupTreeApplesize.x / 2.f,ObjectPopupTreeApplesize.y / 2.f });

    //sapling
    sf::Sprite ObjectPopupTreeSapling(smallTreeTexture);
    ObjectPopupTreeSapling.setPosition({ 950.f,-40.f });
    ObjectPopupTreeSapling.setScale({ 1.5f,1.5f });
    auto ObjectPopupTreeSaplingsize = smallTreeTexture.getSize();
    ObjectPopupTreeSapling.setOrigin({ ObjectPopupTreeSaplingsize.x / 2.f,ObjectPopupTreeSaplingsize.y / 2.f });

    //Object popup conetent stone object
    //stone
    sf::Sprite ObjectPopupStoneStone(StoneTexture);
    ObjectPopupStoneStone.setPosition({ 850.f,-40.f });
    ObjectPopupStoneStone.setScale({ 1.5f,1.5f });
    auto ObjectPopupStoneStonesize = StoneTexture.getSize();
    ObjectPopupStoneStone.setOrigin({ ObjectPopupStoneStonesize.x / 2.f,ObjectPopupStoneStonesize.y / 2.f });


    //Object popup conetent stick object
    //stick
    sf::Sprite ObjectPopupStickstick(StickTexture);
    ObjectPopupStickstick.setPosition({ 850.f,-40.f });
    ObjectPopupStickstick.setScale({ 1.5f,1.5f });
    auto ObjectPopupSticksticksize = StickTexture.getSize();
    ObjectPopupStickstick.setOrigin({ ObjectPopupSticksticksize.x / 2.f,ObjectPopupSticksticksize.y / 2.f });

    //Object popup conetent apple 
    sf::Sprite ObjectPopupAppleapple(AppleTexture);
    ObjectPopupAppleapple.setPosition({ 850.f,-40.f });
    ObjectPopupAppleapple.setScale({ 1.5f,1.5f });
    auto ObjectPopupAppleapplesize = AppleTexture.getSize();
    ObjectPopupAppleapple.setOrigin({ ObjectPopupAppleapplesize.x / 2.f,ObjectPopupAppleapplesize.y / 2.f });


    //inventory
    std::vector<Inventory> Inventorys;
    int TotalStorage = 50;
    bool InventoryOpen = false;
    float InventorySpeed = 8.f;
    sf::RectangleShape InventoryPanel;
    InventoryPanel.setSize({ 350.f, 800.f });
    InventoryPanel.setPosition({ 1400.f, 0.f });
    InventoryPanel.setFillColor(sf::Color(35, 43, 38, 230));
    InventoryPanel.setOutlineThickness(2.f);
    InventoryPanel.setOutlineColor(sf::Color(120, 140, 120));

    //Inventory Title
    sf::Text InventoryTitle(font);
    InventoryTitle.setString("INVENTORY");
    InventoryTitle.setCharacterSize(35);
    InventoryTitle.setOrigin({ InventoryTitle.getLocalBounds().size.x / 2.f,0.f });
    InventoryTitle.setFillColor(sf::Color::White);
    InventoryTitle.setPosition({ 1575.f, 30.f });

    //Log icon
    sf::Sprite LogIcon(LogTexture);
    LogIcon.setPosition({ 1475.f,80.f });
    LogIcon.setScale({ 3.f,3.f });
    auto LogIconsize = LogTexture.getSize();
    LogIcon.setOrigin({ LogIconsize.x / 2.f,0.f });

    //Log Total Amount
    sf::Text LogTotalAmount(font);
    LogTotalAmount.setCharacterSize(23);
    LogTotalAmount.setOrigin({ LogTotalAmount.getLocalBounds().size.x / 2.f,0.f });
    LogTotalAmount.setFillColor(sf::Color::White);
    LogTotalAmount.setPosition({ 1560.f,100.f });

    //log total weight
    sf::Text LogTotalWeight(font);
    LogTotalWeight.setCharacterSize(23);
    LogTotalWeight.setOrigin({ LogTotalWeight.getLocalBounds().size.x / 2.f,0.f });
    LogTotalWeight.setFillColor(sf::Color::White);
    LogTotalWeight.setPosition({ 1560.f,139.f });

    //Stone icon
    sf::Sprite StoneIcon(StoneTexture);
    StoneIcon.setPosition({ 1475.f,176.f });
    StoneIcon.setScale({ 3.f,3.f });
    auto StoneIconsize = StoneTexture.getSize();
    StoneIcon.setOrigin({ StoneIconsize.x / 2.f,0.f });

    //Stone Total Amount
    sf::Text StoneTotalAmount(font);
    StoneTotalAmount.setCharacterSize(23);
    StoneTotalAmount.setPosition({ 1560.f,196.f });
    StoneTotalAmount.setFillColor(sf::Color::White);
    StoneTotalAmount.setOrigin({ StoneTotalAmount.getLocalBounds().size.x / 2.f,0.f });

    //Stone Total Weight
    sf::Text StoneTotalWeight(font);
    StoneTotalWeight.setCharacterSize(23);
    StoneTotalWeight.setOrigin({ StoneTotalWeight.getLocalBounds().size.x / 2.f,0.f });
    StoneTotalWeight.setFillColor(sf::Color::White);
    StoneTotalWeight.setPosition({ 1560.f,235.f });


    //Stick icon
    sf::Sprite StickIcon(StickTexture);
    StickIcon.setPosition({ 1475.f,252.f });
    StickIcon.setScale({ 3.f,3.f });
    auto StickIconsize = StickTexture.getSize();
    StickIcon.setOrigin({ StickIconsize.x / 2.f,0.f });

    //Stick total Amount
    sf::Text StickTotalAmount(font);
    StickTotalAmount.setCharacterSize(23);
    StickTotalAmount.setOrigin({ StickTotalAmount.getLocalBounds().size.x / 2.f,0.f });
    StickTotalAmount.setFillColor(sf::Color::White);
    StickTotalAmount.setPosition({ 1560.f,292.f });

    //stick total weight
    sf::Text StickTotalWeight(font);
    StickTotalWeight.setCharacterSize(23);
    StickTotalWeight.setOrigin({ StickTotalWeight.getLocalBounds().size.x / 2.f,0.f });
    StickTotalWeight.setFillColor(sf::Color::White);
    StickTotalWeight.setPosition({ 1560.f,331.f });

    //apple icon
    sf::Sprite AppleIcon(AppleTexture);
    AppleIcon.setPosition({ 1475.f,360.f });
    AppleIcon.setScale({ 3.f,3.f });
    auto AppleIconsize = AppleTexture.getSize();
    AppleIcon.setOrigin({ AppleIconsize.x / 2.f,0.f });

    //apple Total Amount
    sf::Text AppleTotalAmount(font);
    AppleTotalAmount.setCharacterSize(23);
    AppleTotalAmount.setOrigin({ AppleTotalAmount.getLocalBounds().size.x / 2.f,0.f });
    AppleTotalAmount.setFillColor(sf::Color::White);
    AppleTotalAmount.setPosition({ 1560.f,388.f });

    //apple total weight
    sf::Text AppleTotalWeight(font);
    AppleTotalWeight.setCharacterSize(23);
    AppleTotalWeight.setOrigin({ AppleTotalWeight.getLocalBounds().size.x / 2.f,0.f });
    AppleTotalWeight.setFillColor(sf::Color::White);
    AppleTotalWeight.setPosition({ 1560.f,427.f });

    //Small Tree Icon
    sf::Sprite SmallTreeIcon(smallTreeTexture);
    SmallTreeIcon.setPosition({ 1475.f,436.f });
    SmallTreeIcon.setScale({ 4.f,4.f });
    auto SmallTreeIconsize = smallTreeTexture.getSize();
    SmallTreeIcon.setOrigin({ SmallTreeIconsize.x / 2.f,0.f });

    //Small Tree Total amount
    sf::Text SmallTreeTotalAmount(font);
    SmallTreeTotalAmount.setCharacterSize(23);
    SmallTreeTotalAmount.setOrigin({ SmallTreeTotalAmount.getLocalBounds().size.x / 2.f,0.f });
    SmallTreeTotalAmount.setFillColor(sf::Color::White);
    SmallTreeTotalAmount.setPosition({ 1560.f,484.f });

    //small tree total weight
    sf::Text SmallTreeTotalWeight(font);
    SmallTreeTotalWeight.setCharacterSize(23);
    SmallTreeTotalWeight.setOrigin({ SmallTreeTotalWeight.getLocalBounds().size.x / 2.f,0.f });
    SmallTreeTotalWeight.setFillColor(sf::Color::White);
    SmallTreeTotalWeight.setPosition({ 1560.f,523.f });

    //tree drawing
    for (int treenumber = 0; treenumber < 45; treenumber++) {
        float Treex;
        float Treey;
        bool Treeoverlapping;

        for (int attempt = 0; attempt < 200; attempt++) {

            Treex = static_cast<float>(Treerandomx(gen));
            Treey = static_cast<float>(Treerandomy(gen));

            sf::Sprite temTree(TreeTexture);
            temTree.setPosition({ Treex,Treey });
            temTree.setScale({ 2.f,2.f });

            Treeoverlapping = false;

            for (const auto& existingTree : trees) {
                sf::FloatRect treecheck =
                    existingTree.sprite.getGlobalBounds();

                if (temTree.getGlobalBounds().findIntersection(treecheck)) {
                    Treeoverlapping = true;
                    break;
                }
            }

            if (!Treeoverlapping) {
                trees.emplace_back(
                    treenumber,
                    TreeTexture,
                    sf::Vector2f{ Treex, Treey }
                );

                break;
            }
        }
    }


    //resetting tree Origin
    for (auto& tree : trees) {
        auto Treesize = TreeTexture.getSize();
        tree.sprite.setOrigin({ Treesize.x / 2.f,static_cast<float>(Treesize.y) });
    }


    //drawing stone
    for (int stonenumber = 0;stonenumber < 70;stonenumber++) {
        float Stonex;
        float Stoney;

        bool Stoneoverlapping;

        do {
            Stonex = static_cast<float>(Stonerandomx(gen));
            Stoney = static_cast<float>(Stonerandomy(gen));

            sf::Sprite temStone(StoneTexture);
            temStone.setPosition({ Stonex,Stoney });

            Stoneoverlapping = false;

            for (int checkstone = 0;checkstone < stonenumber;checkstone++) {
                sf::FloatRect stonecheck = stones[checkstone].sprite.getGlobalBounds();

                if (temStone.getGlobalBounds().findIntersection(stonecheck)) {
                    Stoneoverlapping = true;
                    break;
                }
            }
        } while (Stoneoverlapping);

        stones.emplace_back(stonenumber, StoneTexture, sf::Vector2f{ Stonex,Stoney });
    }

    //resetting stone Origin
    for (auto& stone : stones) {
        auto StoneSize = StoneTexture.getSize();
        stone.sprite.setOrigin({ StoneSize.x / 2.f,static_cast<float>(StoneSize.y) });
    }

    //stick drawing
    for (int sticknumber = 0;sticknumber < 130;sticknumber++) {
        float Stickx;
        float Sticky;
        bool Stickoverlapping;

        do {
            Stickx = static_cast<float>(Stickrandomx(gen));
            Sticky = static_cast<float>(Stickrandomy(gen));

            sf::Sprite temStick(StickTexture);
            temStick.setPosition({ Stickx,Sticky });

            Stickoverlapping = false;

            for (int checkstick = 0; checkstick < sticknumber; checkstick++) {
                sf::FloatRect stickcheck = sticks[checkstick].sprite.getGlobalBounds();

                if (temStick.getGlobalBounds().findIntersection(stickcheck)) {
                    Stickoverlapping = true;
                    break;
                }
            }
        } while (Stickoverlapping);

        sticks.emplace_back(sticknumber, StickTexture, sf::Vector2f({ Stickx,Sticky }));
    }

    //resetting Stick Origin
    for (auto& stick : sticks) {
        auto StickSize = StickTexture.getSize();
        stick.sprite.setOrigin({ StickSize.x / 2.f,static_cast<float>(StickSize.y) });
    }

    //apple drawing
    for (int applenumber = 0; applenumber < 50;applenumber++) {
        float Applex;
        float Appley;
        bool Appleoverlapping;

        do {
            Applex = static_cast<float>(Applerandomx(gen));
            Appley = static_cast<float>(Applerandomy(gen));

            sf::Sprite temApple(AppleTexture);
            temApple.setPosition({ Applex,Appley });

            Appleoverlapping = false;

            for (int checkapple = 0; checkapple < applenumber; checkapple++) {
                sf::FloatRect applecheck = apples[checkapple].sprite.getGlobalBounds();

                if (temApple.getGlobalBounds().findIntersection(applecheck)) {
                    Appleoverlapping = true;
                    break;
                }
            }
        } while (Appleoverlapping);

        apples.emplace_back(applenumber, AppleTexture, sf::Vector2f({ Applex,Appley }));
    }

    //resetting apple Origin
    for (auto& apple : apples) {
        auto AppleSize = AppleTexture.getSize();
        apple.sprite.setOrigin({ AppleSize.x / 2.f,static_cast<float>(AppleSize.y) });
    }

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                    // hiting
                    sf::FloatRect HitRange = PickUpCircle.getGlobalBounds();

                    if (CurrentEnergy <= 0) {
                        NoEnergy = true;
                    }
                    else {
                        NoEnergy = false;
                    }
                    for (auto& tree : trees) {
                        sf::FloatRect TreeBounds = tree.sprite.getGlobalBounds();

                        if (TreeBounds.contains(mousePos) && HitRange.findIntersection(TreeBounds)) {
                            if (!NoEnergy) {
                                tree.isHit = true;
                                tree.hitClock.restart();
                                CurrentEnergy -= 2.f;
                                EnergyProgress = CurrentEnergy / MaxEnergy;
                                EnergyBar.setScale({ EnergyProgress, 1.f });
                                tree.health -= 2;
                            }
                            if (NoEnergy) {
                                PopupQueue.push("No Energy");
                            }
                        }
                    }

                    for (auto& stone : stones) {
                        sf::FloatRect StoneBounds = stone.sprite.getGlobalBounds();

                        if (StoneBounds.contains(mousePos) && HitRange.findIntersection(StoneBounds)) {
                            if (!NoEnergy) {
                                stone.isHit = true;
                                stone.hitClock.restart();
                                CurrentEnergy -= 0.7f;
                                EnergyProgress = CurrentEnergy / MaxEnergy;
                                EnergyBar.setScale({ EnergyProgress, 1.f });
                                stone.health -= 2;
                            }
                            if (NoEnergy) {
                                PopupQueue.push("No Energy");
                            }
                        }
                    }

                    for (auto& stick : sticks) {
                        sf::FloatRect StickBounds = stick.sprite.getGlobalBounds();

                        if (StickBounds.contains(mousePos) && HitRange.findIntersection(StickBounds)) {
                            if (!NoEnergy) {
                                stick.isHit = true;
                                stick.hitClock.restart();
                                CurrentEnergy -= 0.5f;
                                EnergyProgress = CurrentEnergy / MaxEnergy;
                                EnergyBar.setScale({ EnergyProgress, 1.f });
                                stick.health -= 2;
                            }
                            if (NoEnergy) {
                                PopupQueue.push("No Energy");
                            }
                        }
                    }

                    for (auto& apple : apples) {
                        sf::FloatRect AppleBounds = apple.sprite.getGlobalBounds();

                        if (AppleBounds.contains(mousePos) && HitRange.findIntersection(AppleBounds)) {
                            if (!NoEnergy) {
                                apple.isHit = true;
                                apple.hitClock.restart();
                                CurrentEnergy -= 0.7f;
                                EnergyProgress = CurrentEnergy / MaxEnergy;
                                EnergyBar.setScale({ EnergyProgress, 1.f });
                                apple.health -= 2;
                            }
                            if (NoEnergy) {
                                PopupQueue.push("No Energy");
                            }
                        }
                    }

                }
            }
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::E) {

                    InventoryOpen = !InventoryOpen;
                }
            }
        }

        //Inventory Show
        if (InventoryOpen) {
            if (InventoryPanel.getPosition().x > 1050.f) {
                InventoryPanel.move({ -InventorySpeed, 0.f });
                InventoryTitle.move({ -InventorySpeed, 0.f });
                LogIcon.move({ -InventorySpeed,0.f });
                LogTotalAmount.move({ -InventorySpeed,0.f });
                LogTotalWeight.move({ -InventorySpeed,0.f });
                StoneIcon.move({ -InventorySpeed,0.f });
                StoneTotalAmount.move({ -InventorySpeed,0.f });
                StoneTotalWeight.move({ -InventorySpeed,0.f });
                StickIcon.move({ -InventorySpeed,0.f });
                StickTotalAmount.move({ -InventorySpeed,0.f });
                StickTotalWeight.move({ -InventorySpeed,0.f });
                AppleIcon.move({ -InventorySpeed,0.f });
                AppleTotalAmount.move({ -InventorySpeed,0.f });
                AppleTotalWeight.move({ -InventorySpeed,0.f });
                SmallTreeIcon.move({ -InventorySpeed,0.f });
                SmallTreeTotalAmount.move({ -InventorySpeed,0.f });
                SmallTreeTotalWeight.move({ -InventorySpeed,0.f });
            }
        }
        else {
            if (InventoryPanel.getPosition().x < 1400.f) {
                InventoryPanel.move({ InventorySpeed, 0.f });
                InventoryTitle.move({ InventorySpeed, 0.f });
                LogIcon.move({ InventorySpeed,0.f });
                LogTotalAmount.move({ InventorySpeed,0.f });
                LogTotalWeight.move({ InventorySpeed,0.f });
                StoneIcon.move({ InventorySpeed,0.f });
                StoneTotalAmount.move({ InventorySpeed,0.f });
                StoneTotalWeight.move({ InventorySpeed,0.f });
                StickIcon.move({ InventorySpeed,0.f });
                StickTotalAmount.move({ InventorySpeed,0.f });
                StickTotalWeight.move({ InventorySpeed,0.f });
                AppleIcon.move({ InventorySpeed,0.f });
                AppleTotalAmount.move({ InventorySpeed,0.f });
                AppleTotalWeight.move({ InventorySpeed,0.f });
                SmallTreeIcon.move({ InventorySpeed,0.f });
                SmallTreeTotalAmount.move({ InventorySpeed,0.f });
                SmallTreeTotalWeight.move({ InventorySpeed,0.f });
            }
        }

        //pop up que
        if (!PopupShow && !PopupQueue.empty()) {
            PopupContent.setString(PopupQueue.front());
            PopupQueue.pop();

            PopupShow = true;
            PopupWaiting = false;
        }

        //Popup Show
        if (PopupShow) {
            if (Popup.getPosition().y < 15.f) {
                Popup.move({ 0.f, PopupSpeedin });
                PopupContent.move({ 0.f,PopupSpeedin });
            }
            else if (!PopupWaiting) {
                PopupWaiting = true;
                PopupClock.restart();
            }
            if (PopupWaiting && PopupClock.getElapsedTime().asSeconds() >= 1.f) {
                PopupShow = false;
                PopupWaiting = false;
            }
        }
        else {
            if (Popup.getPosition().y > -90.f) {
                Popup.move({ 0.f, -PopupSpeedout });
                PopupContent.move({ 0.f,-PopupSpeedout });
            }
        }

        //Object Popup Show
        if (objectPopupShow && !ObjectPopupMoving) {
            if (ObjectPopup.getPosition().y < 15.f) {
                //org
                ObjectPopup.move({ 0.f, PopupSpeedin });
                ObjectPopupContent.move({ 0.f, PopupSpeedin });
                ObjectPopupItem.move({ 0.f, PopupSpeedin });
                //tree
                ObjectPopupTree.move({ 0.f, PopupSpeedin });
                ObjectPopupTreeLog.move({ 0.f, PopupSpeedin });
                ObjectPopupTreeSapling.move({ 0.f, PopupSpeedin });
                ObjectPopupTreeApple.move({ 0.f, PopupSpeedin });
                //stone
                ObjectPopupStone.move({ 0.f,PopupSpeedin });
                ObjectPopupStoneStone.move({ 0.f,PopupSpeedin });
                //stick
                ObjectPopupStickstick.move({ 0.f,PopupSpeedin });
                ObjectPopupStick.move({ 0.f,PopupSpeedin });
                //apple
                ObjectPopupAppleapple.move({ 0.f,PopupSpeedin });
                ObjectPopupApple.move({ 0.f,PopupSpeedin });

            }
            else {
                ObjectPopupWaiting = true;
                ObjectPopupClock.restart();
                ObjectPopupMoving = true;
            }
        }
        else if (ObjectPopupMoving) {

            if (ObjectPopupClock.getElapsedTime().asSeconds() >= 1.f) {
                ObjectPopupMoving = false;
                objectPopupShow = false;
                ObjectPopupWaiting = false;
            }
        }
        else if (!objectPopupShow && !ObjectPopupMoving) {

            if (ObjectPopup.getPosition().y > -100) {

                ObjectPopup.move({ 0.f, -PopupSpeedin });
                ObjectPopupContent.move({ 0.f, -PopupSpeedin });
                ObjectPopupItem.move({ 0.f, -PopupSpeedin });

                //tree
                ObjectPopupTree.move({ 0.f, -PopupSpeedin });
                ObjectPopupTreeLog.move({ 0.f, -PopupSpeedin });
                ObjectPopupTreeSapling.move({ 0.f, -PopupSpeedin });
                ObjectPopupTreeApple.move({ 0.f, -PopupSpeedin });
                //stone 
                ObjectPopupStone.move({ 0.f,-PopupSpeedin });
                ObjectPopupStoneStone.move({ 0.f,-PopupSpeedin });
                //stick
                ObjectPopupStickstick.move({ 0.f,-PopupSpeedin });
                ObjectPopupStick.move({ 0.f,-PopupSpeedin });
                //apple
                ObjectPopupAppleapple.move({ 0.f,-PopupSpeedin });
                ObjectPopupApple.move({ 0.f,-PopupSpeedin });
            }
        }

        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos = window.mapPixelToCoords(mousePixel);

        int newObjectType = 0;

        for (auto& tree : trees) {
            if (tree.sprite.getGlobalBounds().contains(mousePos)) {
                newObjectType = 1;
                break;
            }
        }

        for (auto& stone : stones) {
            if (stone.sprite.getGlobalBounds().contains(mousePos)) {
                newObjectType = 2;
                break;
            }
        }

        for (auto& stick : sticks) {
            if (stick.sprite.getGlobalBounds().contains(mousePos)) {
                newObjectType = 3;
                break;
            }
        }

        for (auto& apple : apples) {
            if (apple.sprite.getGlobalBounds().contains(mousePos)) {
                newObjectType = 4;
                break;
            }
        }

        if (newObjectType != 0) {
            objectPopupShow = true;
            objecttype = newObjectType;

            if (objecttype == 1) {
                ObjectPopupContent.setString("Tree");
            }
            else if (objecttype == 2) {
                ObjectPopupContent.setString("Stone");
            }
            else if (objecttype == 3) {
                ObjectPopupContent.setString("Stick");
            }
            else if (objecttype == 4) {
                ObjectPopupContent.setString("Apple");
            }
        }
        else {
            objectPopupShow = false;
        }

        //movement code

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            player.move({ 0.f,-0.2f });
            PickUpCircle.move({ 0.f,-0.2f });
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            player.move({ 0.f,0.2f });
            PickUpCircle.move({ 0.f,0.2f });
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            player.move({ -0.2f,0.f });
            PickUpCircle.move({ -0.2f,0.f });
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            player.move({ 0.2f,0.f });
            PickUpCircle.move({ 0.2f,0.f });
        }
        if (player.getPosition() != LastPlayerPosition) {
            standingClock.restart();
            PlayerStanding = false;

            LastPlayerPosition = player.getPosition();
        }
        else if (standingClock.getElapsedTime().asSeconds() >= 30.f) {
            PlayerStanding = true;
        }
        if (PlayerStanding == true) {
            if (CurrentEnergy < 100) {
                CurrentEnergy += 0.5f;
                EnergyProgress = CurrentEnergy / MaxEnergy;
                EnergyBar.setScale({ EnergyProgress, 1.f });
            }
            PlayerStanding = false;
        }

        //border logic

        sf::FloatRect bounds = player.getGlobalBounds();

        if (bounds.position.x < 0) {
            player.move({ -bounds.position.x, 0.f });
            PickUpCircle.move({ -bounds.position.x,0.f });
        }

        if (bounds.position.x + bounds.size.x > 1400) {
            player.move({ 1400 - (bounds.position.x + bounds.size.x), 0.f });
            PickUpCircle.move({ 1400 - (bounds.position.x + bounds.size.x), 0.f });
        }

        if (bounds.position.y < 0) {
            player.move({ 0.f, -bounds.position.y });
            PickUpCircle.move({ 0.f, -bounds.position.y });
        }

        if (bounds.position.y + bounds.size.y > 800) {
            player.move({ 0.f , 800 - (bounds.position.y + bounds.size.y) });
            PickUpCircle.move({ 0.f , 800 - (bounds.position.y + bounds.size.y) });
        }

        //hiting
        for (auto& tree : trees) {
            if (tree.isHit) {
                if (tree.hitClock.getElapsedTime().asMilliseconds() < 150) {
                    tree.sprite.setColor(sf::Color(255, 100, 100));
                }
                else {
                    tree.sprite.setColor(sf::Color::White);
                    tree.isHit = false;
                }
            }
        }
        for (auto& stone : stones) {
            if (stone.isHit) {
                if (stone.hitClock.getElapsedTime().asMilliseconds() < 150) {
                    stone.sprite.setColor(sf::Color(255, 100, 100));
                }
                else {
                    stone.sprite.setColor(sf::Color::White);
                    stone.isHit = false;
                }
            }
        }
        for (auto& stick : sticks) {
            if (stick.isHit) {
                if (stick.hitClock.getElapsedTime().asMilliseconds() < 150) {
                    stick.sprite.setColor(sf::Color(255, 100, 100));
                }
                else {
                    stick.sprite.setColor(sf::Color::White);
                    stick.isHit = false;
                }
            }
        }
        for (auto& apple : apples) {
            if (apple.isHit) {
                if (apple.hitClock.getElapsedTime().asMilliseconds() < 150) {
                    apple.sprite.setColor(sf::Color(255, 100, 100));
                }
                else {
                    apple.sprite.setColor(sf::Color::White);
                    apple.isHit = false;
                }
            }
        }


        // harvesting
        int LogdropAmount;
        int StonedropAmount;
        int StickdropAmount;
        int AppledropAmount;
        int SmallTreedropAmount;
        for (auto treeit = trees.begin(); treeit != trees.end();) {
            if (treeit->health <= 0) {
                LogdropAmount = TreeDropAmount(gen);
                AppledropAmount = AppleDropAmount(gen);
                SmallTreedropAmount = SmallTreeDropAmount(gen);

                Inventorys.push_back({
                    1,
                    LogdropAmount,
                    LogdropAmount,
                    1
                    });
                if (AppledropAmount > 0) {
                    Inventorys.push_back({
                        4,
                        AppledropAmount,
                        AppledropAmount,
                        1
                        });
                    std::cout << "ok";
                }
                Inventorys.push_back({
                    5,
                    SmallTreedropAmount,
                    SmallTreedropAmount,
                    1
                    });

                treeit = trees.erase(treeit);


                int Logamount = 0;
                int AppleAmount = 0;
                int SmallTreeAmount = 0;

                for (auto& item : Inventorys) {
                    if (item.TypeID == 1) {
                        Logamount += item.addAmount;
                    }
                    if (AppledropAmount > 0) {
                        if (item.TypeID == 4) {
                            AppleAmount += item.addAmount;
                        }
                    }
                    if (item.TypeID == 5) {
                        SmallTreeAmount += item.addAmount;
                    }
                }
                PopupQueue.push("Collected " + std::to_string(LogdropAmount) + " Logs");
                if (AppledropAmount > 0) {
                    PopupQueue.push("Collected " + std::to_string(AppledropAmount) + " Apples");
                }
                PopupQueue.push("Collected " + std::to_string(SmallTreedropAmount) + " Sapling");
                LogTotalAmount.setString("Total: " + std::to_string(Logamount));
                std::ostringstream LogWeightText;
                LogWeightText << std::fixed << std::setprecision(2) << Logamount * 1.5;
                LogTotalWeight.setString("Weight(kg): " + LogWeightText.str());
                if (AppledropAmount > 0) {
                    AppleTotalAmount.setString("Total: " + std::to_string(AppleAmount));
                    std::ostringstream AppleWeightText;
                    AppleWeightText << std::fixed << std::setprecision(2) << AppleAmount * 0.5;
                    AppleTotalWeight.setString("Weight(kg): " + AppleWeightText.str());
                }
                SmallTreeTotalAmount.setString("Total: " + std::to_string(SmallTreeAmount));
                std::ostringstream SmallTreeWeightText;
                SmallTreeWeightText << std::fixed << std::setprecision(2) << SmallTreeAmount * 0.5;
                SmallTreeTotalWeight.setString("Weight(kg): " + SmallTreeWeightText.str());
                std::cout << "Total Logs: " << Logamount << std::endl;
            }
            else {
                ++treeit;
            }
        }
        for (auto stoneit = stones.begin(); stoneit != stones.end();) {
            if (stoneit->health <= 0) {
                StonedropAmount = StoneDropAmount(gen);

                Inventorys.push_back({
                    2,
                    StonedropAmount,
                    StonedropAmount,
                    1
                    });

                stoneit = stones.erase(stoneit);

                int Stoneamount = 0;

                for (auto& item : Inventorys) {
                    if (item.TypeID == 2) {
                        Stoneamount += item.addAmount;
                    }
                }
                PopupQueue.push("Collected " + std::to_string(StonedropAmount) + " Stones");
                StoneTotalAmount.setString("Total: " + std::to_string(Stoneamount));
                std::ostringstream StoneWeightText;
                StoneWeightText << std::fixed << std::setprecision(2) << Stoneamount * 1.0;
                StoneTotalWeight.setString("Weight(kg): " + StoneWeightText.str());
                std::cout << "Total Stone:" << Stoneamount << std::endl;
            }
            else {
                ++stoneit;
            }
        }
        for (auto stickit = sticks.begin(); stickit != sticks.end();) {
            if (stickit->health <= 0) {
                StickdropAmount = StickDropAmount(gen);

                Inventorys.push_back({
                    3,
                    StickdropAmount,
                    StickdropAmount,
                    1
                    });

                stickit = sticks.erase(stickit);

                int Stickamount = 0;

                for (auto& item : Inventorys) {
                    if (item.TypeID == 3) {
                        Stickamount += item.addAmount;
                    }
                }
                PopupQueue.push("Collected " + std::to_string(StickdropAmount) + " Sticks");
                StickTotalAmount.setString("Total: " + std::to_string(Stickamount));
                std::ostringstream StickWeightText;
                StickWeightText << std::fixed << std::setprecision(2) << Stickamount * 0.5;
                StickTotalWeight.setString("Weight(kg): " + StickWeightText.str());
                std::cout << "Total Stick:" << Stickamount << std::endl;
            }
            else {
                ++stickit;
            }
        }
        for (auto appleit = apples.begin(); appleit != apples.end();) {
            if (appleit->health <= 0) {
                AppledropAmount = AppleDropAmount(gen);

                Inventorys.push_back({
                    4,
                    AppledropAmount,
                    AppledropAmount,
                    1
                    });

                appleit = apples.erase(appleit);

                int appleamount = 0;

                for (auto& item : Inventorys) {
                    if (item.TypeID == 4) {
                        appleamount += item.addAmount;
                    }
                }
                PopupQueue.push("Collected " + std::to_string(AppledropAmount) + " Apple");
                AppleTotalAmount.setString("Total: " + std::to_string(appleamount));
                std::ostringstream AppleWeightText;
                AppleWeightText << std::fixed << std::setprecision(2) << appleamount * 0.5;
                AppleTotalWeight.setString("Weight(kg): " + AppleWeightText.str());
            }
            else {
                ++appleit;
            }
        }



        //render List
        std::vector<renderObject> renderList;

        //store Tree y position
        for (auto& tree : trees) {
            renderList.push_back({
                 tree.sprite.getPosition().y,
                 &tree.sprite
                });
        }

        //store stone y position
        for (auto& stone : stones) {
            renderList.push_back({
                stone.sprite.getPosition().y,
                &stone.sprite
                });
        }

        //store stick y position
        for (auto& stick : sticks) {
            renderList.push_back({
                stick.sprite.getPosition().y,
                &stick.sprite
                });
        }

        //store apple y position
        for (auto& apple : apples) {
            renderList.push_back({
                apple.sprite.getPosition().y,
                &apple.sprite
                });
        }

        //store player y position
        renderList.push_back({
            player.getPosition().y,
            &player
            });

        //y-sorting
        std::sort(renderList.begin(), renderList.end(),
            [](const renderObject& a, const renderObject& b) {
                return a.y < b.y;
            });

        window.clear();

        //drawing
        for (int y = 0; y < 800; y += 32) {

            for (int x = 0; x < 1400; x += 32) {

                grass.setPosition({ (float)x,(float)y });
                window.draw(grass);
            }
        }
        window.draw(PickUpCircle);
        for (auto& object : renderList)
        {
            window.draw(*object.sprite);
        }
        window.draw(EnergyBarBackground);
        window.draw(EnergyBar);
        window.draw(InventoryPanel);
        window.draw(InventoryTitle);
        window.draw(LogIcon);
        window.draw(LogTotalAmount);
        window.draw(LogTotalWeight);
        window.draw(StoneIcon);
        window.draw(StoneTotalAmount);
        window.draw(StoneTotalWeight);
        window.draw(StickIcon);
        window.draw(StickTotalAmount);
        window.draw(StickTotalWeight);
        window.draw(AppleIcon);
        window.draw(AppleTotalAmount);
        window.draw(AppleTotalWeight);
        window.draw(SmallTreeIcon);
        window.draw(SmallTreeTotalAmount);
        window.draw(SmallTreeTotalWeight);
        window.draw(Popup);
        window.draw(PopupContent);
        window.draw(ObjectPopup);
        window.draw(ObjectPopupContent);
        window.draw(ObjectPopupItem);
        if (objecttype == 1) {
            window.draw(ObjectPopupTreeLog);
            window.draw(ObjectPopupTree);
            window.draw(ObjectPopupTreeApple);
            window.draw(ObjectPopupTreeSapling);
        }
        if (objecttype == 2) {
            window.draw(ObjectPopupStone);
            window.draw(ObjectPopupStoneStone);
        }
        if (objecttype == 4) {
            window.draw(ObjectPopupAppleapple);
            window.draw(ObjectPopupApple);
        }
        if (objecttype == 3) {
            window.draw(ObjectPopupStickstick);
            window.draw(ObjectPopupStick);
        }
        window.display();
    }
    return 0;
}