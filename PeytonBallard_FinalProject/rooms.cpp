// this file holds every room, item, lock and clue file in the game
// to add a room, add an id to RoomId in types.h, then add a block here, items are made with the helpers in builders.h
#include "rooms.h"
#include "builders.h"
#include "puzzle.h"
#include "state.h"

// this function builds every room and fills it with its items, locks and clue files
void buildWorld() {
    // the cell block, where the player starts

    // create the cell (the starting room, one state only)
    Room &cell = rooms[ROOM_CELL];
    cell.name = "The Cell";
    cell.description[0] = cell.description[1] =
        "A damp concrete cell. Water drips into a drain in the floor, and a rotting cot sags against one wall. "
        "A door to the east hangs ajar. A heavy iron door to the north has a keyhole.";
    cell.exits[EAST] = ROOM_BATH;
    cell.exits[NORTH] = ROOM_GAS;
    lockExit(cell, NORTH, "key", "The iron door is locked.", "The key turns with a heavy clunk. The north door creaks open.");
    addItem(ROOM_CELL, plainItem("cot", "A cot with a mattress stained through. Whoever lay here before you lay here a very long time.", 0));
    addItem(ROOM_CELL, revealing(plainItem("drain", "A rusted drain in the floor. Something small glints in the grate: a lighter.", 0), "lighter"));
    addItem(ROOM_CELL, hide(toolItem("lighter", "A dented brass lighter. It still works.", 0)));

    // create the bathroom (vent closed -> vent open)
    Room &bath = rooms[ROOM_BATH];
    bath.name = "The Bathroom";
    bath.description[0] = "A cramped, filthy bathroom. A clogged toilet, a sink under a shattered mirror, "
                          "a blood stained drain in the floor, and a vent held shut by a single screw. The cell is west.";
    bath.description[1] = "A cramped, filthy bathroom. A clogged toilet, a sink under a shattered mirror, "
                          "a blood stained drain in the floor, and an open vent with its cover on the floor. The cell is west.";
    bath.toolNeeded = "screwdriver";
    bath.stateChangeText = "The last screw spins out and the cover drops. Behind it, something is wedged in the dark: a flashlight.";
    bath.revealOnChange = "flashlight";
    bath.exits[WEST] = ROOM_CELL;
    addItem(ROOM_BATH, plainItem("toilet", "You roll your sleeve up and stick your hand inside trying to unclog there's nothing inside, why did you do that?", 0));
    addItem(ROOM_BATH, plainItem("drain", "A drain in the tiles, stained dark red. You decide not to wonder whose blood it is.", 0));
    addItem(ROOM_BATH, plainItem("mirror", "Shattered. A hundred cracked pieces of you stare back, and none of them look quite alive.", 0));
    addItem(ROOM_BATH, revealing(plainItem("sink", "Brown water sits above a clogged drain. Something metal is wedged in it: a key. It comes free with a tug.", 0), "key"));
    addItem(ROOM_BATH, withState1Text(plainItem("vent", "A rusty vent cover held shut by one screw. You'd need a screwdriver.", 0),
                                      "The vent hangs open, empty and dark."));
    addItem(ROOM_BATH, hide(toolItem("key", "A small iron key, slick with grime.", 0)));
    addItem(ROOM_BATH, hide(toolItem("flashlight", "A heavy flashlight. The batteries still hold a charge.", 0)));

    // create the gas room, called the storage closet (unlit -> lit with the flashlight, the lighter is fatal here)
    Room &gas = rooms[ROOM_GAS];
    gas.name = "The Storage Closet";
    gas.description[0] = "A sickly sweet smell fills the air and makes your head swim. It is too dark to see more "
                         "than the faint outline of a shelf against the wall.";
    gas.description[1] = "The flashlight beam cuts through the haze. Doorways lead east and west, and a door stands to the north. "
                         "A shelf lines the wall. The cell is south. The smell still makes you light headed, and you can see why: "
                         "a broken pipe with gas leaking out sits by the shelf.";
    gas.toolNeeded = "flashlight";
    gas.stateChangeText = "The beam cuts through the dark. You can make out doorways east and west, and a door to the north.";
    gas.explosive = true;
    gas.exits[SOUTH] = ROOM_CELL;
    gas.exits[EAST] = ROOM_STORAGE;
    gas.exits[WEST] = ROOM_DINGY;
    gas.exits[NORTH] = ROOM_VALVE;
    gas.safeText = "The sickly smell has faded. The air is only stale now.";
    gas.darkExit[EAST] = gas.darkExit[WEST] = gas.darkExit[NORTH] = false;
    lockExit(gas, NORTH, "valve key", "The north door is locked. There must be a key somewhere.",
             "The valve key turns and the north door grinds open onto the sound of ticking pipes.");
    addItem(ROOM_GAS, revealing(plainItem("shelf", "Dusty metal shelving. Behind a stack of rotting paper you find a letter and a screwdriver.", 0),
                                "letter,screwdriver"));
    addItem(ROOM_GAS, plainItem("pipe", "A split pipe. Gas hisses out of it in a thin, steady stream.", 1));
    addItem(ROOM_GAS, hide(fileItem("letter", "A folded letter, brittle with damp. Use it to read it properly.", 0, 1, "letter",
        "To whoever wakes in the cell. The gas never leaves this room, so keep every flame away from it. "
        "The exit is not where they told you. Do not trust the lights.\n")));
    addItem(ROOM_GAS, hide(toolItem("screwdriver", "A flathead screwdriver with a cracked handle.", 0)));

    // the west wing: the dingy corridor, chapel, rack hall, and lower cells

    // create the dingy corridor (stable -> collapsed when the pressure valve is released)
    Room &dingy = rooms[ROOM_DINGY];
    dingy.name = "The Dingy Corridor";
    dingy.description[0] = "The hallway is dingy and in bad shape. The tile bends beneath your feet, and there are markings "
                           "along the base of the wall in the corner. A broken light fixture hangs in the middle of the wall. "
                           "The storage closet is east, a door leads west, an arched doorway leads north to a chapel, "
                           "and iron bound doors lead south.";
    dingy.description[1] = "A hole has opened in the middle of the floor. Far below you see a pool of liquid with a red hue. "
                           "The room smells metallic, and you can no longer go through to the storage closet. "
                           "A door still leads west, an arched doorway north, and iron bound doors south.";
    dingy.exits[EAST] = ROOM_GAS;
    dingy.exits[WEST] = ROOM_CATWALK;
    dingy.exits[NORTH] = ROOM_CHAPEL;
    dingy.exits[SOUTH] = ROOM_RACK;
    dingy.stateBlockedDir = EAST;
    dingy.stateBlockedText = "The floor has collapsed where the way to the storage closet used to be.";
    addItem(ROOM_DINGY, markingItem("marking", "White chalk numbers are scrawled on the corner tile, half hidden by grime.", 0, 0));
    addItem(ROOM_DINGY, revealing(plainItem("fixture", "A broken light fixture. Its cover hangs open and a folded note is tucked inside.", 0), "fixture note"));
    addItem(ROOM_DINGY, hide(fileItem("fixture note", "A damp folded note, the handwriting shaky. Use it to read it properly.", 0, 7, "fixture_note",
        "Whatever happens, I don't want to go swimming in Iron Lake. The water remembers.\n")));

    // create the chapel (unlit -> candles lit with the lighter)
    Room &chapel = rooms[ROOM_CHAPEL];
    chapel.name = "The Chapel";
    chapel.description[0] = "A long, narrow room with a vaulted ceiling. It is too dark to see anything but the dull shine of an altar "
                            "at the far end. The dingy corridor is south.";
    chapel.description[1] = "Candles along the altar burn with a steady flame. Rows of pews face the altar, and a confessional booth "
                            "with a closed curtain stands against one wall. Words are carved into the stone above the altar: "
                            "WEIGH THE SOUL. The dingy corridor is south.";
    chapel.toolNeeded = "lighter";
    chapel.stateChangeText = "You touch the flame to the candles along the altar, one by one, and the chapel flickers into view.";
    chapel.exits[SOUTH] = ROOM_DINGY;
    addItem(ROOM_CHAPEL, plainItem("candles", "Fat candles, burned low. The wax has run down and pooled on the altar rail.", 1));
    addItem(ROOM_CHAPEL, plainItem("pews", "Rows of splintered pews. Some are scored with deep gouges, as though people clawed at them while they prayed.", 1));
    addItem(ROOM_CHAPEL, plainItem("altar", "A stone slab, stained dark. A scale of black iron stands on it. One pan is heavy, the other is empty and swinging.", 1));
    addItem(ROOM_CHAPEL, plainItem("confessional", "A wooden booth. A grate in the wall is worn smooth. Behind it, someone is breathing slowly, in and out, in and out. "
                                   "When you look closer there is nothing there.", 1));
    addItem(ROOM_CHAPEL, fileItem("prayer card", "A small prayer card left on a pew. Use it to read it properly.", 1, 6, "prayer_card",
        "Prayer for the weighed. May the lights be kind to you. May you find your way, and may the water remember you.\n"));
    addItem(ROOM_CHAPEL, markingItem("marking", "White candle wax has been dripped into a string of numbers along the altar rail.", 1, 2));

    // create the rack hall (a lever opens the hatch to the lower cells)
    Room &rack = rooms[ROOM_RACK];
    rack.name = "The Rack Hall";
    rack.description[0] = rack.description[1] =
        "A hall of iron and old wood. A rack stands at the center, its ropes black with age, and tools hang along the walls whose "
        "purpose you would rather not guess at. A hollow iron figure, an iron maiden, stands open in one corner. "
        "A lever is set into the wall beside a grated hatch in the floor. The dingy corridor is north.";
    rack.exits[NORTH] = ROOM_DINGY;
    rack.exits[SOUTH] = ROOM_LOWER;
    lockExit(rack, SOUTH, "", "The hatch in the floor is shut.", "");
    addItem(ROOM_RACK, revealing(plainItem("rack", "Wooden beams, leather straps and a crank worn smooth by hands. "
                                            "Something is tucked into the frame under the beam: a key.", 0), "records key"));
    addItem(ROOM_RACK, hide(toolItem("records key", "A flat brass key stamped RECORDS.", 0)));
    addItem(ROOM_RACK, trap(plainItem("iron maiden", "A hollow iron figure, doors hanging open. The inner faces are studded with spikes, "
                                       "dark with old rust. You would have to step inside to see any more of it.", 0),
        "You step inside to look closer. The doors swing shut behind you, slowly, and the spikes find you.", DEATH_PIERCED));
    addItem(ROOM_RACK, unlocksExit(withUse(plainItem("lever", "A heavy iron lever beside the hatch.", 0),
        "You haul the lever. Chains rattle and the hatch grinds open onto a stairway leading down.", "", false), SOUTH));
    addItem(ROOM_RACK, plainItem("log", "A ledger nailed to the wall: a column of names, each one marked 'WEIGHED', and next to some of them a number. "
                                 "The numbers are tallies of how many times the rack was used before the subject 'remembered'.", 0));
    addItem(ROOM_RACK, markingItem("marking", "White numbers are chalked across the cross beam of the rack.", 0, 5));

    // create the lower cells (dry -> flooded when the pressure valve is released)
    Room &lower = rooms[ROOM_LOWER];
    lower.name = "The Lower Cells";
    lower.description[0] = "Narrow stone stairs end in a row of tiny cells, their doors rusted open. Water seeps down the walls and "
                           "the floor is slick with red slime. The stairs lead north.";
    lower.description[1] = "Red water fills the cells to the ceiling.";
    lower.exits[NORTH] = ROOM_RACK;
    lower.deathOnEnter = "You hurry down the stairs into the lower cells. Red water meets you at the bottom, rising to your chest, "
                         "then your chin, then over your head.";
    lower.deathState = 1;
    lower.deathKind = DEATH_DROWN;
    addItem(ROOM_LOWER, plainItem("cells", "Each cell is the size of a coffin stood on its end. Fingernails have worn grooves into the stone around every door.", 0));
    addItem(ROOM_LOWER, plainItem("bones", "A scatter of small bones in the slime, picked clean. Nothing has been down here for a long time, and nothing has needed to be.", 0));
    addItem(ROOM_LOWER, plainItem("wall", "Scratched in a spiral: 'WEIGHED THREE TIMES. NOT HEAVY ENOUGH TO FALL. NOT LIGHT ENOUGH TO RISE. "
                                  "THEY LEFT ME HERE TO DECIDE.'", 0));

    // create the catwalk (cage down -> cage pulled up)
    Room &cat = rooms[ROOM_CATWALK];
    cat.name = "The Catwalk";
    cat.description[0] = "A narrow metal catwalk runs over a wide chamber. Far below, red tinted water laps at the pillars. "
                         "Metal cages hang submerged from chains beneath the walkway, and something glints inside one of them. "
                         "The dingy corridor is east, a door leads north, and a door leads south.";
    cat.description[1] = "A narrow metal catwalk runs over a wide chamber. Far below, red tinted water laps at the pillars. "
                         "One cage now hangs dripping above the surface, its door open. "
                         "The dingy corridor is east, a door leads north, and a door leads south.";
    cat.exits[EAST] = ROOM_DINGY;
    cat.exits[NORTH] = ROOM_SUBJECT;
    cat.exits[SOUTH] = ROOM_WARD;
    lockExit(cat, SOUTH, "", "The door to the south is locked. It rattles in its frame.",
             "You throw your shoulder into the door and the lock gives way.", 2);
    addItem(ROOM_CATWALK, plainItem("water", "Red tinted and thick. You can't see the bottom, and you don't want to touch it.", 0));
    addItem(ROOM_CATWALK, withUse(plainItem("cage", "A metal cage hangs from a chain, mostly under the red water. A key glints inside it. "
                                  "The chain looks strong enough to haul up.", 0),
        "You haul on the chain. Red water streams off the cage as it rises, and you work the key out through the bars.",
        "cell key", true));
    addItem(ROOM_CATWALK, hide(toolItem("cell key", "A small key crusted with red rust. It must open a cell somewhere.", 0)));
    addItem(ROOM_CATWALK, markingItem("marking", "White paint has been daubed in numbers along the railing, just above the water.", 0, 1));

    // create the subject's room (creature alive -> dead)
    Room &subj = rooms[ROOM_SUBJECT];
    subj.name = "The Subject Room";
    subj.description[0] = "A bare, stained room. A heavy grey blanket lies in the middle of the floor, and it is moving, "
                          "rising and falling as though something underneath it is breathing. Chains hang from the walls. "
                          "Doors lead north and south.";
    subj.description[1] = "The room is still. A limp blanket soaked dark with blood lies in the middle of the floor, and chains hang "
                          "empty from the walls. Doors lead north and south.";
    subj.exits[SOUTH] = ROOM_CATWALK;
    subj.exits[NORTH] = ROOM_TUNNEL;
    subj.toolNeeded = "knife";
    subj.stateChangeText = "You rip the blanket back and drive the knife down again and again until the thing underneath stops moving. "
                           "A blood soaked note slides out of the folds.";
    subj.revealOnChange = "blood soaked note";
    addItem(ROOM_SUBJECT, withState1Text(deadly(plainItem("blanket", "A heavy grey blanket. It shifts as you look at it.", 0),
        "You pull the blanket back. Something wet and many jointed lunges out from underneath it, and the room goes red.", DEATH_TORN),
        "The blanket lies limp and soaked in blood. Nothing moves underneath it any more."));
    addItem(ROOM_SUBJECT, plainItem("chains", "Heavy chains bolted to the walls, ending in cuffs sized for something much bigger than a person. "
                                    "The stone beneath them is worn into grooves.", 0));
    addItem(ROOM_SUBJECT, hide(fileItem("blood soaked note", "A note soaked through with blood. Use it to read it properly.", 0, 2, "blood_soaked_note",
        "They called me Subject 7. Whatever they promised, the way out is not real. "
        "Find the sunken tunnel and wait until the water is gone. Do not go swimming in Iron Lake.\n")));
    addItem(ROOM_SUBJECT, markingItem("marking", "White chalk numbers are scratched low on the wall, as if by someone lying on the floor.", 0, 3));

    // create the submerged tunnel (flooded -> drained by the pressure valve, entering it flooded is fatal)
    Room &tunnel = rooms[ROOM_TUNNEL];
    tunnel.name = "The Submerged Tunnel";
    tunnel.description[0] = "Red water fills the tunnel to the ceiling.";
    tunnel.description[1] = "The tunnel has drained, leaving red silt and shallow puddles. Old tally marks climb the walls. "
                            "A second punchcard machine is bolted to the far wall. The subject room is south.";
    tunnel.exits[SOUTH] = ROOM_SUBJECT;
    tunnel.deathOnEnter = "You wade into the red water. It tastes of iron. It closes over your head and doesn't let you back up.";
    tunnel.deathState = 0;
    tunnel.deathKind = DEATH_DROWN;
    addItem(ROOM_TUNNEL, plainItem("silt", "Red silt, packed hard. Footprints are pressed into it, hundreds of them, all heading toward the machine.", 1));
    addItem(ROOM_TUNNEL, doorItem("punchcard machine", "A twin of the machine in the exit corridor, caked in silt. It reads only the true key. "
                                  "(Use 'create' to write your words into your solution file, then use the machine.)", 1, 1));

    // the ward and what lies beyond it

    // create the ward
    Room &ward = rooms[ROOM_WARD];
    ward.name = "The Ward";
    ward.description[0] = ward.description[1] =
        "A surgery ward. Blood and flesh are strewn across the floor, the tables and the walls. Medical tools lie everywhere, "
        "and some of them have melted into twisted shapes as though eaten by acid. Doors lead north and south. "
        "A locked door stands to the east, and blood seeps out from beneath a locked door to the west.";
    ward.exits[NORTH] = ROOM_CATWALK;
    ward.exits[SOUTH] = ROOM_EXIT;
    ward.exits[WEST] = ROOM_DARKCELL;
    ward.exits[EAST] = ROOM_PADDED;
    lockExit(ward, WEST, "cell key", "The door is locked. Blood seeps from beneath it.",
             "The key grinds in the lock and the door swings inward. Blood runs out across your shoes.");
    lockExit(ward, EAST, "bloody key", "The door to the east is locked tight.",
             "The bloody key fits. The east door scrapes open over a floor of torn stuffing.");
    addItem(ROOM_WARD, plainItem("tools", "Scalpels, saws and clamps. Some are intact. Others have melted into slumped, pitted metal.", 0));
    addItem(ROOM_WARD, plainItem("flesh", "You really don't want to look any closer than you already have.", 0));
    addItem(ROOM_WARD, plainItem("chart", "A surgeon's chart clipped to a table: 'Subject 12. Weighed: wanting. Procedure repeated until "
                                 "the subject stops asking what they did.'", 0));
    addItem(ROOM_WARD, markingItem("marking", "White numbers are chalked on the side of a steel table, half hidden under the blood.", 0, 4));

    // create the pitch black cell (dark -> lit with the flashlight)
    Room &dark = rooms[ROOM_DARKCELL];
    dark.name = "The Pitch Black Cell";
    dark.description[0] = "Total darkness. Something warm and wet drips steadily nearby, and the air tastes of iron.";
    dark.description[1] = "The flashlight beam shows blood seeping out of the walls and pooling across the floor. A body lies slumped in the corner.";
    dark.exits[EAST] = ROOM_WARD;
    dark.toolNeeded = "flashlight";
    dark.stateChangeText = "The beam shows blood leaking from every seam of the walls, and a body slumped in the corner.";
    addItem(ROOM_DARKCELL, revealing(plainItem("blood", "A river of blood creeps across the floor toward the door, thick enough to hide things in. "
                                               "Something small and metal glints in it.", 1), "bloody key"));
    addItem(ROOM_DARKCELL, hide(toolItem("bloody key", "A small key slick with blood.", 1)));
    addItem(ROOM_DARKCELL, revealing(plainItem("body", "A stiff, cold body slumped against the wall. One hand is clamped tight around a knife.", 1), "knife"));
    addItem(ROOM_DARKCELL, hide(toolItem("knife", "A short blade, slick with old blood.", 1)));
    addItem(ROOM_DARKCELL, markingItem("marking", "White numbers are scratched into the floor beside the body, as though in its last moments.", 1, 7));

    // create the padded room (all other doors jammed, a hole leads east)
    Room &pad = rooms[ROOM_PADDED];
    pad.name = "The Padded Room";
    pad.description[0] = pad.description[1] =
        "Every surface is padded except for one wall that has been torn open, and fluff is strewn everywhere. "
        "A large hole in the concrete leads east into an interrogation room's observation chamber. "
        "The door you came in by is to the west. Every other door is jammed shut.";
    pad.exits[EAST] = ROOM_OBSERVE;
    pad.exits[WEST] = ROOM_WARD;
    addItem(ROOM_PADDED, plainItem("padding", "Stained grey padding, torn and sagging.", 0));
    addItem(ROOM_PADDED, plainItem("fluff", "Handfuls of stuffing drift across the floor.", 0));
    addItem(ROOM_PADDED, plainItem("door", "The other doors are jammed shut. They have never opened and they never will.", 0));
    addItem(ROOM_PADDED, plainItem("hole", "A ragged hole punched through the concrete. Beyond it you can see a room with a glass wall.", 0));
    addItem(ROOM_PADDED, plainItem("restraints", "A canvas jacket with too many buckles lies on the floor. The sleeves are chewed through.", 0));
    addItem(ROOM_PADDED, markingItem("marking", "White numbers are written in fluff clogged ink along the edge of the torn wall.", 0, 6));

    // create the observation chamber, through the hole in the padded room
    Room &obs = rooms[ROOM_OBSERVE];
    obs.name = "The Observation Chamber";
    obs.description[0] = obs.description[1] =
        "A narrow chamber behind a long pane of one-way glass. On the other side is an interrogation room. "
        "A note and a key lie together on a desk. The hole in the wall leads west into the padded room, and a door leads east.";
    obs.exits[WEST] = ROOM_PADDED;
    obs.exits[EAST] = ROOM_INTERROGATE;
    addItem(ROOM_OBSERVE, plainItem("glass", "One-way glass. The interrogation room beyond is empty, and the table is scratched with tally marks.", 0));
    addItem(ROOM_OBSERVE, fileItem("note", "A typed note about the subject, from before it was confined. Use it to read it properly.", 0, 3, "interview_note",
        "Interview log, before confinement. Subject 7 has stopped speaking. "
        "Tomorrow we release the lock and move it to the blanket room. It's waiting for us to try, and it knows.\n"));
    addItem(ROOM_OBSERVE, toolItem("valve key", "A brass key on a tag that reads: VALVE ROOM.", 0));
    addItem(ROOM_OBSERVE, markingItem("marking", "White numbers are scratched into the desk, beside the note.", 0, 8));

    // create the interrogation room
    Room &interro = rooms[ROOM_INTERROGATE];
    interro.name = "The Interrogation Room";
    interro.description[0] = interro.description[1] =
        "A bare room with a steel table and two chairs bolted to the floor. A single lamp hangs over the table, swinging a little though "
        "there is no draught. One wall is a mirror, and you know who is on the other side of it. "
        "The observation chamber is west.";
    interro.exits[WEST] = ROOM_OBSERVE;
    addItem(ROOM_INTERROGATE, plainItem("table", "Steel, scratched with thousands of tally marks. Some are fresh.", 0));
    addItem(ROOM_INTERROGATE, plainItem("chairs", "Two chairs bolted to the floor. One of them has leather straps and a drain beneath it.", 0));
    addItem(ROOM_INTERROGATE, plainItem("recorder", "A reel to reel tape recorder with the tape still threaded. Pressed play, it says in a calm voice: "
                                        "'Tell us what you did. Tell us again. You are not being punished. You are being made light.'", 0));
    addItem(ROOM_INTERROGATE, markingItem("marking", "White numbers have been scratched into the table with fingernails.", 0, 8));

    // the east wing: the storage room, records room, warden's office, valve room, and furnace room

    // create the storage room (unlit <-> lit, starts lit)
    Room &storage = rooms[ROOM_STORAGE];
    storage.name = "The Storage Room";
    storage.description[0] = "Total darkness. Somewhere inside the walls a motor hums. You can feel a breaker box bolted "
                             "beside the doorway. The storage closet is west, and a door leads east.";
    storage.description[1] = "A wide, low room under buzzing lights. Crates are stacked against the walls and a breaker box "
                             "is bolted beside the doorway. The storage closet is west, and a door leads east.";
    // the storage room starts lit
    storage.state = 1;
    storage.exits[WEST] = ROOM_GAS;
    storage.exits[EAST] = ROOM_RECORDS;
    lockExit(storage, EAST, "records key", "The door to the east is locked. A plaque reads: RECORDS.",
             "The records key turns and the east door swings open on a smell of old paper.");
    addItem(ROOM_STORAGE, plainItem("crates", "Wooden crates, stacked high. The delivery address has been scraped off every one, "
                                    "and each is sealed shut with nails and tape.", 1));
    addItem(ROOM_STORAGE, markingItem("marking", "White numbers are chalked on a shipping label peeling off the wall beside the crates.", 1, 2));
    addItem(ROOM_STORAGE, revealing(linked(switchItem("breaker box",
        "A grey breaker box with a handwritten note taped to the front.", 0,
        "You flip the breaker. The lights die with a groan, and far off a motor starts to hum.",
        "You flip the breaker back. The lights stutter on and the distant hum dies away."), ROOM_VALVE), "breaker note"));
    addItem(ROOM_STORAGE, hide(fileItem("breaker note", "A handwritten note taped to the breaker box. Use it to read it properly.", 0, 8, "breaker_note",
        "QUIRK: the valve room and the storage room cannot be on at the same time. "
        "Flipping this breaker switches the power between them.\n")));

    // create the records room
    Room &records = rooms[ROOM_RECORDS];
    records.name = "The Records Room";
    records.description[0] = records.description[1] =
        "Rows of iron filing cabinets, drawers hanging open. Pages carpet the floor. Every folder is stamped WEIGHED. "
        "The storage room is west, and a door leads north.";
    records.exits[WEST] = ROOM_STORAGE;
    records.exits[NORTH] = ROOM_OFFICE;
    addItem(ROOM_RECORDS, plainItem("cabinets", "Thousands of folders, one for every subject. Some drawers are labelled in a language you almost recognise.", 0));
    addItem(ROOM_RECORDS, fileItem("intake file", "A thin folder on a desk, with Subject 7 written on the tab. Use it to read it properly.", 0, 4, "intake_file",
        "Intake record, Subject 7. The soul is weighed on arrival and, if it is not light enough, weighed again. "
        "Refused every offer to forget. Recommended for the blanket room until it is quiet.\n"));
    addItem(ROOM_RECORDS, markingItem("marking", "White numbers are inked on the spine of a single folder.", 0, 6));

    // create the warden's office
    Room &office = rooms[ROOM_OFFICE];
    office.name = "The Warden's Office";
    office.description[0] = office.description[1] =
        "A tidy office in a place with no tidiness. A heavy desk faces a framed portrait with its face scratched out. "
        "A clock on the wall has stopped at a time that never changes. The records room is south.";
    office.exits[SOUTH] = ROOM_RECORDS;
    addItem(ROOM_OFFICE, plainItem("portrait", "A man in a high collar. Someone has scratched his face away, and it was not done in anger. "
                                    "It was done carefully, over many years.", 0));
    addItem(ROOM_OFFICE, plainItem("clock", "Stopped. Underneath it someone has written: 'TIME IS THE FIRST THING THEY TAKE.'", 0));
    addItem(ROOM_OFFICE, revealing(plainItem("desk", "A heavy oak desk. The top drawer has a loose front.", 0), "journal"));
    addItem(ROOM_OFFICE, revealing(plainItem("drawer", "The top drawer. Under a stack of blank forms is a heavy furnace key.", 0), "furnace key"));
    addItem(ROOM_OFFICE, hide(toolItem("furnace key", "A black iron key, warm to the touch.", 0)));
    addItem(ROOM_OFFICE, hide(fileItem("journal", "A leather journal, open to the last page. Use it to read it properly.", 0, 5, "wardens_journal",
        "Warden's journal. I tell each subject the red door is the way out. "
        "Behind it, something has been waiting for years, and its patience is the cruellest thing in the building. "
        "Some nights I hear water moving in the sunken drains beneath the floor. "
        "If anyone ever clears them I will have to release the lock myself.\n")));

    // create the valve room, north of the gas room (unpowered -> powered by the breaker in the storage room)
    Room &valve = rooms[ROOM_VALVE];
    valve.name = "The Valve Room";
    valve.description[0] = "Pitch black. Pipes tick and creak all around you and the sweet gas smell is strong. "
                           "The storage closet is south, and a warm iron door stands to the east.";
    valve.description[1] = "Emergency lights hum to life. Pipes cover the walls and end in two large motorised valves, a gas valve "
                           "and a pressure valve. The storage closet is south, and a warm iron door stands to the east.";
    valve.exits[SOUTH] = ROOM_GAS;
    valve.exits[EAST] = ROOM_FURNACE;
    lockExit(valve, EAST, "furnace key", "The iron door to the east is locked. The metal is warm.",
             "The furnace key turns and the east door groans open on a wave of heat.");
    addItem(ROOM_VALVE, valveItem("gas valve", "A large red wheel on the gas line. A tag reads: 'SHUT-OFF. Line pressure must be released before turning.'", 1));
    addItem(ROOM_VALVE, valveItem("pressure valve", "A heavy lever on a thick pipe that drops through the floor. A tag reads: 'RELEASE. "
                                  "Clears the old drains. WARNING: the lower cells will flood and the corridor above will not hold.'", 1));
    addItem(ROOM_VALVE, markingItem("marking", "White numbers are stamped into a brass plate beside the valves.", 1, 3));

    // create the furnace room (fatal to enter while the gas is still on)
    Room &furnace = rooms[ROOM_FURNACE];
    furnace.name = "The Furnace Room";
    furnace.description[0] = furnace.description[1] =
        "A brick furnace fills the room, fed by a fat pipe from the gas line. With the gas shut off, its fire has gone out, "
        "leaving only warm ash and a smell of burnt hair. Shovels lean against bone white ash heaps. The valve room is west.";
    furnace.exits[WEST] = ROOM_VALVE;
    furnace.igniteText = "You step into the furnace room and the gas in the air touches the pilot flame. The world turns white, and then black.";
    addItem(ROOM_FURNACE, plainItem("furnace", "A cast iron door hangs open. Inside, the ash is full of small, pale shapes you decide not to count.", 0));
    addItem(ROOM_FURNACE, plainItem("ash", "Fine grey ash, still warm. It clings to your fingers and does not come off.", 0));
    addItem(ROOM_FURNACE, plainItem("shovels", "A stoker's shovels. A scrap of paper is wedged in one handle: 'Nobody here burns. That is the worst of it. "
                                    "They only wait to.'", 0));
    addItem(ROOM_FURNACE, markingItem("marking", "White numbers are painted on the furnace door, dulled by soot.", 0, 7));

    // create the exit corridor, where the bad ending is

    Room &exitRoom = rooms[ROOM_EXIT];
    exitRoom.name = "The Exit Corridor";
    exitRoom.description[0] = exitRoom.description[1] =
        "A short hallway ending in a heavy door. A red exit sign glows above it, and beside the door stands a modified "
        "punchcard machine with a slot sized for a sheet of paper. Red numbers have been painted wherever there was room. "
        "The ward is north.";
    exitRoom.exits[NORTH] = ROOM_WARD;
    addItem(ROOM_EXIT, plainItem("door", "A heavy steel door with no handle. Something behind it is breathing, slowly and patiently.", 0));
    addItem(ROOM_EXIT, markingItem("exit sign", "The red sign flickers. Beneath it, in dripping red paint, is a string of numbers.", 0, 9));
    addItem(ROOM_EXIT, markingItem("doorframe", "Red numbers are painted down the doorframe, smeared where something dragged against it.", 0, 10));
    addItem(ROOM_EXIT, markingItem("stencil", "A red stencil on the floor, worn thin by countless feet, still shows a string of numbers.", 0, 11));
    addItem(ROOM_EXIT, markingItem("plate", "A red plate is screwed to the side of the machine. Raised numbers spell a string across it.", 0, 12));
    addItem(ROOM_EXIT, markingItem("stain", "A rust red stain on the ceiling has dried into a string of numbers.", 0, 13));
    addItem(ROOM_EXIT, doorItem("punchcard machine", "A modified punchcard machine. It wants a sheet of paper with a certain piece of text on it. "
                                "(Use 'create' to write your words into your solution file, then use the machine.)", 0, 0));
}
