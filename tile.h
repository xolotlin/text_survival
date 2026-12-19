#include <cstdlib>
#include <cstdint>
#include <array>

// use uint8_t for  1 byte instead of 4
enum class TileType : uint8_t {

    empty = 0, // no tile
    player,
    grass,
    water,
    rock,
    tree,
    mountain,
    count // track count
};

class Tile {
    private:
        TileType tile;
    public:
        Tile();
        ~Tile() = default;
};
