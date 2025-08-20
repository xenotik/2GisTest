import random

filename = "las_test_file.txt"
words = [
  "apple", "banana", "orange", "kiwi", "grape", "melon", "pear", "peach", "agava", "pine",
  "lemon", "Mango", "Lime", "cherry", "plum", "apricot", "fig", "date", "papaya", "guava",
  "coconut", "nectarine", "tangerine", "pomegranate", "blueberry", "raspberry", "blackberry", "cranberry", "currant", "passionfruit",
  "dragonfruit", "starfruit", "lychee", "durian", "jackfruit", "rambutan", "grapefruit", "boysenberry", "elderberry", "mulberry",
  "persimmon", "quince", "soursop", "longan", "gooseberry", "salak", "tamarind", "jabuticaba", "marionberry", "cantaloupe",
  "honeydew", "plantain", "sapodilla", "breadfruit", "ugli", "yuzu", "kumquat", "clementine", "miraclefruit", "feijoa",
  "chempedak", "bilberry", "medlar", "acerola", "cloudberry", "bael", "barberry", "huckleberry", "camu", "naranjilla",
  "pitaya", "physalis", "ackee", "ambarella", "bignay", "calamansi", "carambola", "chico", "dewberry", "emblic",
  "hornedmelon", "ilama", "imbe", "indianfig", "jambul", "jostaberry", "kepel", "langsat", "lucuma", "mamoncillo",
  "monstera", "nonifruit", "olive", "rowan", "santol", "serviceberry", "sloe", "whitecurrant", "ziziphus", "grumichama",
  "appleberry", "bananaberry", "orangelime", "kiwimelon", "grapefruitmint", "pearpine", "peachplum", "agavaberry", "pinepeach", "lemonmint",
  "mangoberry", "limeberry", "sugarfruit", "bittersweet", "sweetfruit", "spicyberry", "zestberry", "tropicfruit", "coldfruit", "hotfruit",
  "icyberry", "coolfruit", "smoothberry", "bitterberry", "sourfruit", "brightfruit", "greenfruit", "redfruit", "purplefruit", "yellowfruit",
  "colorfruit", "earthberry", "skyberry", "cloudberry", "stormfruit", "rainfruit", "sunfruit", "moonfruit", "starfruitx", "galaxyfruit",
  "spaceberry", "cosmosfruit", "novafruit", "asterberry", "rocketfruit", "alienfruit", "marsfruit", "venusfruit", "uranusfruit", "plutoberry",
  "berryblast", "fruitstorm", "fruitwave", "fruitzone", "fruitfield", "fruitland", "fruitcity", "fruitlake", "fruitriver", "fruitbay",
  "fruitgarden", "fruitforest", "fruitwood", "fruitpark", "fruitlane", "fruitcorner", "fruitmarket", "fruitshop", "fruitstand", "fruitcart",
  "fruitbowl", "fruitbag", "fruitbox", "fruittray", "fruitplate", "fruitcup", "fruitfork", "fruitknife", "fruitpeeler", "fruitboard",
  "fruitjuice", "fruitshake", "fruitblend", "fruitmix", "fruitcocktail", "fruitcrush", "fruitfreeze", "fruitjam", "fruitmarmalade", "fruitsyrup",
  "fruitpaste", "fruitcream", "fruitmousse", "fruitdessert", "fruitpie", "fruitcake", "fruitbar", "fruitroll", "fruitchew", "fruitgum",
  "fruitgummy", "fruitdrop", "fruitpop", "fruitlollipop", "fruittart", "fruitdonut", "fruitcookie", "fruitbiscuit", "fruitwafer", "fruitcracker",
  "fruitchip", "fruitnugget", "fruitpowder", "fruitdust", "fruitflake", "fruitchunk", "fruitcube", "fruitring", "fruitloop", "fruittwist",
  "fruitstring", "fruitlace", "fruitstick", "fruitbite", "fruitburst", "fruitexplosion", "fruitbomb", "fruitfusion", "fruitvibe", "fruitpulse",
  "fruitflare", "fruitfire", "fruitflash", "fruitglow", "fruitlight", "fruitshine", "fruitbeam", "fruitray", "fruitglimmer", "fruitblink",
  "fruittwinkle", "fruitgleam", "fruitstar", "fruitnova", "fruitorbit", "fruitcore", "fruitseed", "fruitbud", "fruitleaf", "fruittwig",
  "fruitstem", "fruitbark", "fruitroot", "fruitvine", "fruitbranch", "fruitbloom", "fruitblossom", "fruitflower", "fruitpetal", "fruitcrown",
  "fruitcap", "fruitcover", "fruitcoat", "fruitarmor", "fruitshield", "fruitbubble", "fruitdrop2", "fruitbeam2", "fruitstorm2", "fruitedge"
];

lines_count = 100000  # количество строк

with open(filename, "w") as f:
    for _ in range(lines_count):
        line_words = random.choices(words, k=10)  # 10 слов в строке
        line = " ".join(line_words)
        f.write(line + "\n")
    f.close
    print(f"Файл '{filename}' успешно создан.")