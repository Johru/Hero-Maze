#include "sprites.h"
#include <iostream>
#include <vector>

struct SpriteEntry {
    SpriteName  name;
    std::string filename;       
    SDL_Texture* texture = nullptr;
};

static std::vector<SpriteEntry> spriteTable = {
    { SpriteName::Floor,                  "floor.png"                   },
    { SpriteName::Wall,                   "wall.png"                    },
    { SpriteName::HeroUp,                 "hero-up.png"                 },
    { SpriteName::HeroDown,               "hero-down.png"               },
    { SpriteName::HeroLeft,               "hero-left.png"               },
    { SpriteName::HeroRight,              "hero-right.png"              },
    { SpriteName::Skeleton,               "skeleton.png"                },
    { SpriteName::Boss,                   "boss.png"                    },
    { SpriteName::Blood,                  "blood.png"                   },
    { SpriteName::Key,                    "key.png"                     },
    { SpriteName::YouDied,                "youdied.png"                 },
    { SpriteName::Potion,                 "potion.png"                  },
    { SpriteName::BlackDoor,              "blackdoor.png"               },
    { SpriteName::DoorOpen,               "dooropen.png"                },
    { SpriteName::Guard,                  "guard.png"                   },
    { SpriteName::Witch,                  "witch.png"                   },
    { SpriteName::GreenDoor,              "greendoor.png"               },
    { SpriteName::GreenDoorOpen,          "greendooropen.png"           },
    { SpriteName::GreenChest,             "greenchest.png"              },
    { SpriteName::GreenChestOpen,         "greenchestopen.png"          },
    { SpriteName::RedDoor,                "reddoor.png"                 },
    { SpriteName::RedDoorOpen,            "reddooropen.png"             },
    { SpriteName::RedChest,               "redchest.png"                },
    { SpriteName::RedChestOpen,           "redchestopen.png"            },
    { SpriteName::GreenKey,               "greenkey.png"                },
    { SpriteName::RedKey,                 "redkey.png"                  },
    { SpriteName::BlueKey,                "bluekey.png"                 },
    { SpriteName::PButton,                "pbutton.png"                 },
    { SpriteName::PdButton,               "pdbutton.png"                },
    { SpriteName::Square,                 "square.png"                  },
    { SpriteName::Space,                  "space.png"                   },
    { SpriteName::Spaced,                 "spaced.png"                  },
    { SpriteName::Up,                     "up.png"                      },
    { SpriteName::Upd,                    "upd.png"                     },
    { SpriteName::Down,                   "down.png"                    },
    { SpriteName::Downd,                  "downd.png"                   },
    { SpriteName::Left,                   "left.png"                    },
    { SpriteName::Leftd,                  "leftd.png"                   },
    { SpriteName::Right,                  "right.png"                   },
    { SpriteName::Rightd,                 "rightd.png"                  },
    { SpriteName::Escape,                 "escape.png"                  },
    { SpriteName::Escaped,                "escaped.png"                 },
    { SpriteName::Pause,                  "pause.png"                   },
    { SpriteName::Unpause,                "unpause.png"                 },
    { SpriteName::Sword,                  "sword.png"                   },
    { SpriteName::Sword2,                 "sword2.png"                  },
    { SpriteName::Sword3,                 "sword3.png"                  },
    { SpriteName::HeartFrame,             "heartframe.png"              },
    { SpriteName::HeartFill,              "heartfill.png"               },
    { SpriteName::HeartMask,              "heartmask.png"               },
    { SpriteName::InnerCornerLeftTop,     "inner-corner-left-top.png"   },
    { SpriteName::InnerCornerRightTop,    "inner-corner-right-top.png"  },
    { SpriteName::InnerCornerLeftBottom,  "inner-corner-left-bottom.png"},
    { SpriteName::InnerCornerRightBottom, "inner-corner-right-bottom.png"},
    { SpriteName::OuterCornerLeftTop,     "outer-corner-left-top.png"   },
    { SpriteName::OuterCornerRightTop,    "outer-corner-right-top.png"  },
    { SpriteName::OuterCornerLeftBottom,  "outer-corner-left-bottom.png"},
    { SpriteName::OuterCornerRightBottom, "outer-corner-right-bottom.png"},
    { SpriteName::OuterEdgeTop,           "outer-edge-top.png"          },
    { SpriteName::OuterEdgeBottom,        "outer-edge-bottom.png"       },
    { SpriteName::OuterEdgeLeft,          "outer-edge-left.png"         },
    { SpriteName::OuterEdgeRight,         "outer-edge-right.png"        },
    { SpriteName::InnerEdgeTop,           "inner-edge-top.png"          },
    { SpriteName::InnerEdgeBottom,        "inner-edge-bottom.png"       },
    { SpriteName::InnerEdgeLeft,          "inner-edge-left.png"         },
    { SpriteName::InnerEdgeRight,         "inner-edge-right.png"        },
    { SpriteName::InnerBackground,        "innerbackground.png"         },
    { SpriteName::OuterBackground,        "outerbackground.png"         },
    { SpriteName::OrnamentShield,         "ornamentshield.png"          },
    { SpriteName::SquareFrame,            "square-frame.png"            },
    { SpriteName::OverkillOffSmall,       "overkill-off-small.png"      },
    { SpriteName::OverkillOffMedium,      "overkill-off-medium.png"     },
    { SpriteName::OverkillOffLarge,       "overkill-off-large.png"      },
    { SpriteName::OverkillOnSmall,        "overkill-on-small.png"       },
    { SpriteName::OverkillOnMedium,       "overkill-on-medium.png"      },
    { SpriteName::OverkillOnLarge,        "overkill-on-large.png"       },
    { SpriteName::Gold,                   "gold.png"                    },
    { SpriteName::Score,                  "score.png"                   },
    { SpriteName::Wasd,                   "wasd.png"                    },
};

bool loadSprites(SDL_Renderer* renderer) {
    std::vector<std::string> failed;
    std::string imgPath = std::string(CMAKE_SOURCE_DIR) + "/assets/img/";

    for (auto& entry : spriteTable) {
        std::string fullPath = imgPath + entry.filename;
        SDL_Texture* tex = IMG_LoadTexture(renderer, fullPath.c_str());
        if (tex == nullptr) {
            std::cerr << "Failed to load sprite: " << fullPath
                << " — " << IMG_GetError() << std::endl;
            failed.push_back(entry.filename);
        }
        else {
            entry.texture = tex;
        }
    }

    if (!failed.empty())
        std::cerr << failed.size() << " sprite(s) failed to load" << std::endl;

    return failed.empty();
}

SDL_Texture* getSprite(SpriteName name) {
    for (auto& entry : spriteTable) {
        if (entry.name == name) {
            if (entry.texture == nullptr) {
                std::cerr << "Sprite not loaded: " << entry.filename << std::endl;
                return nullptr;
            }
            return entry.texture;
        }
    }
    std::cerr << "Sprite not found in table" << std::endl;
    return nullptr;
}

void freeSprites() {
    for (auto& entry : spriteTable) {
        if (entry.texture != nullptr) {
            SDL_DestroyTexture(entry.texture);
            entry.texture = nullptr;
        }
    }
}