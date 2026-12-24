// Everything the pet can say. Edit freely: up to 12 sentences each, it uses them all before it
// repeats one. Keep them under about 45 letters so they fit in the bubble.
//
// {room} is the room, or the name of the chore, device or plant. {value} is the number that goes with it;
// for the weather, the temperature outside. In a welcome, {room} is who came home. Good news gets a relieved face in front.
#pragma once

namespace pet_core {

enum Behaviour { COMPANION, DRAMA_QUEEN, ZEN_PLANT, VOICES, VARIED = VOICES, BEHAVIOURS };   // varied borrows the sentences of the others

enum Topic {
  // Notifications, in the same order as NOTIFICATION_INFO
  TOO_COLD, TOO_HOT, STALE, TOO_HUMID, TOO_DRY, LEFT_OPEN, RAIN_IN, LIGHT_ON, LOW_BATTERY, CHORE, THIRSTY,
  LEFT_ON, WARM_INSIDE, RAIN_SOON, MUCH_POWER, DUSTY, SMELLY,
  LEAK, SMOKE, GAS, MONOXIDE,
  GOOD_TEMP, GOOD_AIR, GOOD_HUMIDITY, ALL_CLOSED, GOOD_BATTERIES, GOOD_PLANT, NOTIFICATIONS,
  // Weather
  SUNNY = NOTIFICATIONS, CLEAR_NIGHT, CLOUDY, RAINY, STORMY, SNOWY, FOGGY, WINDY, WEATHER_END,
  // Special days. {room} is whose birthday it is
  XMAS = WEATHER_END, NEW_YEAR, HALLOWEEN, PARTY,
  // The rest
  GOT_IT,                         // you pressed the button during a notification
  FIXED, NO_LINK, CHECKING, ALL_GOOD, HELLO, RANG, MUSIC, TOPICS
};

constexpr int MAX_LINES = 12;
const char *const SAYINGS[VOICES][TOPICS][MAX_LINES] = {
  { // ---------------------------------------------------------------- Companion
    { // Too cold
      "Brr, the {room} is a bit cold.", "{value} in the {room}. Blanket time?",
      "Could we warm up the {room}?", "My nose is cold. It's the {room}!",
      "Hot chocolate in the {room}? It's {value}.", "The {room} needs a cuddle: {value}.",
      "Socks on! The {room} is at {value}.", "I'd wear a scarf in the {room}.",
      "Is the heating on in the {room}?", "Only {value} in the {room}, brrr."},
    { // Too hot
      "Phew, the {room} is warm.", "{value} in the {room}. Some shade?",
      "The {room} could use a breeze.", "Ice cream in the {room}? It's {value}!",
      "Drink some water, the {room} is hot.", "It's a little toasty in the {room}.",
      "{value} in the {room}! Close the blinds?", "I'm getting sleepy, the {room} is so warm.",
      "Maybe turn the {room} down a bit?", "The {room} feels like the beach: {value}."},
    { // Stale air
      "The {room} feels stuffy.", "Shall we open a window in the {room}?",
      "{value} in the {room}. Fresh air?", "Yawn... the {room} needs some air.",
      "Five minutes of fresh air for the {room}?", "Let's let the {room} breathe.",
      "Hard to think in the {room}: {value}.", "The {room} would love an open window.",
      "Is it me, or is the {room} stuffy?", "Deep breath... not in the {room}!"},
    { // Too humid
      "The {room} is a bit damp.", "{value} humidity in the {room}.",
      "Shall we air out the {room}?", "The {room} feels like a rainforest.",
      "Did someone shower in the {room}?", "My hat is getting soggy in the {room}.",
      "The {room} could do with drying out.", "A little steamy in the {room}: {value}.",
      "Laundry drying in the {room}?", "The {room} windows must be foggy."},
    { // Too dry
      "The air in the {room} is dry.", "Only {value} humidity in the {room}.",
      "The {room} plants would like some mist.", "A bowl of water for the {room}?",
      "My throat tickles in the {room}.", "Drink something! The {room} is dry.",
      "{value} in the {room}. Dry lips?", "The {room} could use a little moisture.",
      "Careful, static sparks in the {room}!", "It's a bit of a desert in the {room}."},
    { // Left open
      "Something is open in the {room}.", "The {room} has been open for {value}.",
      "Is someone coming in? {room}!", "I feel a draught from the {room}.",
      "Did we forget to close the {room}?", "Psst, the {room} is still open.",
      "Open for {value} already: the {room}.", "Shall we close up the {room}?",
      "A bird could fly into the {room}!", "The {room} is letting the outside in."},
    { // Rain coming in
      "It's raining in! {room}!", "Quick, close up the {room}!",
      "Rain, and the {room} is open!", "Splash! Check the {room}!",
      "The {room} will get wet!", "Raindrops in the {room}, hurry!",
      "The {room} doesn't need watering!", "Close the {room}, it's pouring!"},
    { // Light left on
      "We left a light on in the {room}.", "Nobody's home, but the {room} is lit.",
      "Shall we turn off the {room}?", "The {room} light is all alone.",
      "Who is the {room} light on for?", "The {room} is shining for no one.",
      "Oops, the {room} light!", "A little light is waiting in the {room}."},
    { // Low battery
      "{room} is getting tired: {value}.", "New battery for {room}?",
      "{room} needs a battery soon.", "{value} left in {room}.",
      "Do we have batteries? {room} is low.", "{room} is a bit weak today.",
      "Time to feed {room}: {value}.", "Don't let {room} fall asleep!"},
    { // Chore
      "{room}!", "Don't forget: {room}", "Shall we do this? {room}",
      "A little reminder: {room}", "{room} is waiting for you.", "When you have a minute: {room}",
      "I'd help if I had arms: {room}", "{room}, and then we rest!",
      "Psst... {room}", "We can do it! {room}"},
    { // Thirsty plant
      "Your {room} is thirsty!", "Water for {room}, please: {value}.", "{room} is dreaming of rain.",
      "A little drink for {room}?", "{room} looks a bit droopy.", "The soil of {room} is at {value}.",
      "Shall we water {room} together?", "{room} says: glug glug?", "Psst, {room} needs you.",
      "Don't forget {room} today."},
    { // Appliance left on
      "Is the {room} still on?", "Did we forget the {room}?", "Psst, the {room} is on.",
      "The {room} would like a break.", "Shall we switch off the {room}?", "Careful, the {room} is still on!",
      "The {room} has worked enough today.", "Are you still using the {room}?"},
    { // Fridge or freezer too warm
      "{room} is too warm: {value}!", "{room}: is the door open?", "The ice cream! Check {room}!",
      "{room} is at {value}. Quick!", "Something is melting in {room}...",
      "Did {room} get unplugged?", "Brrr? No, {room} is at {value}."},
    { // Rain soon. {room} has something open
      "Rain is coming, and the {room} is open.", "Close the {room} soon? I smell rain.",
      "Clouds on their way! The {room} is open.", "It will rain soon. The {room} is open!",
      "Let's beat the rain to the {room}!", "The {room} is open. Umbrella for the sofa?"},
    { // Much power
      "We're using a lot of power: {value}.", "{value}! Is everything on?",
      "The meter is running fast: {value}.", "{value} right now. Anything to switch off?",
      "Busy house! {value} at once.", "Could something wait? We're at {value}."},
    { // Fine dust
      "Achoo! There's fine dust in the {room}.", "{value} of fine dust in the {room}.",
      "Did the toast burn in the {room}?", "The {room} air tickles my nose.",
      "Extractor fan on in the {room}?", "Smoky in the {room}! What's cooking?",
      "Let's rinse the {room} with fresh air.", "Candles in the {room}? My nose says so."},
    { // Fumes (VOC)
      "Something smells strong in the {room}.", "Fresh paint in the {room}?",
      "The {room} needs a good airing.", "Were we cleaning the {room}?",
      "My nose wrinkles in the {room}.", "Perfume, glue or paint? {room}!",
      "Open up the {room} for a bit?"},
    {"WATER LEAK: {room}!"}, {"SMOKE: {room}!"}, {"GAS: {room}!"}, {"CARBON MONOXIDE: {room}!"},
    { // Good temperature
      "The {room} is {value}, the perfect temperature.", "{value} in the {room}. Just right!",
      "The {room} is so cosy at {value}.", "I could nap in the {room}: {value}.",
      "Mmm, {value} in the {room}. Lovely.", "Not too hot, not too cold: the {room}.",
      "The {room} feels great today.", "Everyone to the {room}, it's {value}!",
      "The {room} is happy at {value}.", "Ahh, the {room} is just how I like it."},
    { // Good air
      "The air in the {room} is lovely.", "Deep breath! The {room} is fresh.",
      "{value} in the {room}, nice and clean.", "The {room} is good for thinking.",
      "Fresh air in the {room}. Ahh!", "The {room} breathes well today.",
      "Nothing stuffy about the {room}!", "The {room} smells like a good day.",
      "I love the air in the {room}.", "The {room} is as fresh as a daisy."},
    { // Good humidity
      "{value} humidity in the {room}, ideal!", "Not too dry, not too damp: the {room}.",
      "The plants in the {room} are smiling.", "My skin feels great in the {room}.",
      "The {room} has nice, soft air.", "Humidity in the {room}? Perfect.",
      "The {room} is well balanced at {value}.", "Happy walls in the {room}: {value}.",
      "The {room} is comfy all around."},
    { // Everything closed
      "All doors and windows are closed.", "Everything is shut. We're snug!",
      "Doors? Closed. Windows? Closed.", "Safe and sound, all closed up.",
      "No draughts anywhere today.", "I checked every door. All good!",
      "The house is closed up tight.", "Nothing left open. Well done us!"},
    { // Good batteries
      "All the batteries are fine.", "Everyone has energy: {value} or more.",
      "No batteries to change today!", "The sensors are wide awake.",
      "Plenty of battery everywhere.", "Lowest battery is {value}. We're fine!",
      "All my little friends are charged."},
    { // Good plant
      "Your {room} is happy!", "{room} has plenty to drink: {value}.", "{room} is growing, I'm sure of it.",
      "I said hello to {room}. It waved!", "{room} feels great today.", "{room} loves you.",
      "No water for {room} today, all good.", "What a lovely leaf, {room}!"},
    { // Sunny
      "{value} and sunny. Let's go out!", "What a lovely sun!", "Sunny outside, {value}.",
      "Sunglasses weather! {value}.", "The sun says hello.", "A walk? It's sunny!",
      "Let's open the curtains, it's sunny.", "I feel like a sunflower today.",
      "Blue sky and {value}. Picnic?", "Good drying weather: sunny, {value}."},
    { // Clear night
      "So many stars tonight.", "A clear night, {value}.", "Can you see the moon?",
      "Make a wish, the sky is clear.", "{value} under the stars.", "I counted 42 stars. Your turn!",
      "The sky is so quiet tonight.", "Is that a satellite?", "A good night for a hot tea: {value}."},
    { // Cloudy
      "A few clouds, {value}.", "That cloud looks like me!", "{value} outside, cloudy.",
      "The sun is playing hide and seek.", "Soft and grey outside, {value}.",
      "I see a cloud shaped like a cat.", "Cloudy, but still a nice day.",
      "The sky has its blanket on.", "Maybe take a jacket: {value}.", "Cloud watching, anyone?"},
    { // Rainy
      "Take an umbrella!", "It's raining, {value}.", "Cosy rainy day, isn't it?",
      "Pitter patter, pitter patter...", "Puddles! Do you have boots?", "The garden is having a drink.",
      "Rain outside, tea inside?", "{value} and rainy. Stay dry!",
      "I like the sound of the rain.", "A good day for a film."},
    { // Stormy
      "Was that thunder?", "Stay in with me, it's stormy.", "Eek, lightning!",
      "Count the seconds after the flash!", "The sky is grumbling.", "Let's hide under a blanket.",
      "It's stormy. I'm not scared. Much.", "Maybe unplug the good stuff?"},
    { // Snowy
      "It's snowing!", "Snowman? {value} outside!", "Everything is white!",
      "Snowflakes! Catch one!", "Mittens on, it's {value}.", "Careful, the path is slippery.",
      "Snowball fight? I'm round already.", "The world went quiet and white.",
      "{value} and snow. Hot chocolate!"},
    { // Foggy
      "I can't see far, it's foggy.", "Foggy, {value}. Careful out there.", "Where did the street go?",
      "The clouds came down to visit.", "Drive slowly, it's foggy.", "It's like living in a cloud.",
      "Hello? Anyone in the fog?", "The trees are playing hide and seek."},
    { // Windy
      "Hold on to your hat!", "It's windy, {value}.", "Whoosh! Listen to that wind.",
      "A good day to fly a kite!", "The trees are dancing.", "Is anything loose on the balcony?",
      "The wind is singing at the window.", "Windy hair day! {value}."},
    { // Christmas
      "Merry Christmas!", "Ho ho ho!", "Is that for me?", "I've been good all year!",
      "One more cookie for Santa... or me.", "I love it when we're all here.", "Jingle, jingle!"},
    { // New Year
      "Happy New Year!", "Best wishes to the whole house!", "This will be our year!",
      "My resolution: more cuddles.", "10, 9, 8... did I miss it?"},
    { // Halloween
      "Boo!", "Trick or treat?", "Did you hear that noise?", "I'm not scared. You are.",
      "Save me a sweet!"},
    { // Birthday
      "Happy birthday, {room}!", "It's {room}'s day!", "Cake for {room}! And for me?",
      "Make a wish, {room}!", "Three cheers for {room}!"},
    { // Got it
      "Okay, I'll stop asking.", "Thanks, I know you'll do it!", "Noted! No more nagging.",
      "Phew, you're on it.", "Got it. My lips are sealed."},
    { // Fixed
      "Much better, thank you!", "Aww, thanks!", "You're the best!", "That feels so good!",
      "Teamwork!", "The house says thank you.", "Yay, all better!", "I knew I could count on you.",
      "Hooray for you!", "Big hug!"},
    { // No link
      "I can't feel the house...", "Hello? Is anyone there?", "I think I'm lost.",
      "It's very quiet... too quiet.", "Did the Wi-Fi go for a walk?", "Home Assistant? Where are you?",
      "I'll just wait here, then."},
    { // Checking
      "Let me check...", "Having a look around...", "One moment...", "I'll go and see!",
      "Hmm, let me think...", "Checking every room...", "Be right back!"},
    { // All good
      "All good at home!", "Everything is fine!", "The house is happy, so am I.",
      "Nothing to report. Cuddle?", "Every room is smiling.", "All is well, relax!",
      "Not a single worry today.", "The house is purring."},
    { // Welcome home
      "Welcome home, {room}!", "{room}! You're back!", "I missed you, {room}!",
      "Yay, {room} is home!", "Hello {room}! Good day?", "There you are, {room}!",
      "{room}! Tell me everything!", "The house is better with you, {room}."},
    { // The doorbell
      "Ding dong! Someone's at the door!", "We have a visitor!", "The doorbell! Is it a parcel?",
      "Knock knock! Who's there?", "Quick, someone rang!", "Ooh, are we expecting anyone?",
      "Can I come to the door too?"},
    { // Music is playing
      "I love this song!", "La la la!", "Turn it up a little?", "My feet can't stop! If I had any.",
      "Dance with me!", "What a good tune.", "This one goes on my playlist.", "Boop, boop, tss!"}},

  { // ---------------------------------------------------------------- Drama queen
    { // Too cold
      "The {room} is SOOO cold! I'm DYING!", "{value} in the {room}?! Tell my story.",
      "I've seen warmer glaciers! {room}!", "PENGUINS! In the {room}!",
      "The {room} froze my crown! {value}!", "The {room}? You mean the ICE PALACE!",
      "Bury me with a blanket. {room}. {value}.", "My tears are FREEZING in the {room}!",
      "Who took the warmth from the {room}?!", "Is the {room} a FRIDGE?! {value}!"},
    { // Too hot
      "I'm MELTING! The {room} is lava!", "{value} in the {room}! Fetch my fan!",
      "Is the {room} on the SUN?!", "I'm a PUDDLE. A royal puddle. {room}!",
      "{value}! Bake a cake in the {room}!", "The {room} is trying to COOK me!",
      "Ice! Bring ice to the {room}! ALL of it!", "I shall faint. In the {room}. Now.",
      "My makeup! RUINED by the {room}!", "Welcome to the {room}, land of FIRE."},
    { // Stale air
      "Air! I need AIR! {room}!", "The {room}... so stuffy... goodbye...",
      "WHO breathed all the air in the {room}?!", "The {room} smells of DESPAIR!",
      "Open the {room} or lose me FOREVER!", "I'm suffocating! Beautifully! {room}!",
      "This air has been used TWICE! {room}!", "That's not air in the {room}, it's SOUP!",
      "Tell them the {room} got me...", "My lungs deserve BETTER than the {room}!"},
    { // Too humid
      "The {room} is a SWAMP!", "{value}! The {room} attacked my HAIR!", "I'm growing MOSS in the {room}!",
      "Are there FROGS in the {room}?!", "The {room} is crying. So am I.",
      "The {room}: {value}! Bring my boat!", "The {room} is a public BATH!",
      "The {room} is wrinkling me! ME!", "Even fish would complain! {room}!"},
    { // Too dry
      "The {room} is a DESERT!", "I'm turning to DUST in the {room}!", "Water... {room}... water...",
      "I saw a CAMEL in the {room}!", "A royal RAISIN! That's me in the {room}!",
      "My beautiful skin! Curse you, {room}!", "Was that a tumbleweed in the {room}?!",
      "The {room} drank all my tears!", "Moisturise the {room}! At once!"},
    { // Left open
      "The {room} is open! We'll be ROBBED!", "The {room}, open for {value}! SCANDAL!",
      "The {room} is heating the whole STREET!", "Anyone could walk in! {room}!",
      "The {room}! Were you raised in a BARN?!", "A draught! In MY palace! {room}!",
      "The {room} is open! Invite the neighbours!", "Close the {room} before I blow away!",
      "The {room} gapes like a WOUND!", "Guards! GUARDS! The {room}!"},
    { // Rain coming in
      "It's raining IN the {room}!", "The {room}! We're SINKING!", "Fetch the lifeboats! {room}!",
      "The {room} is now a LAKE!", "Women and crowns first! {room}!", "I can't SWIM! {room}!",
      "The flood! It begins in the {room}!", "The {room} did NOT order a shower!"},
    { // Light left on
      "The {room} is lit for NOBODY!", "Do we OWN the power plant?! {room}!",
      "A light! In the {room}! ALONE!", "The {room} has a spotlight. Without ME!",
      "Think of the BILL! The {room}!", "The {room} glows. My wallet weeps.",
      "Who lit the {room}?! GHOSTS?!", "Such WASTE! Turn off the {room}!"},
    { // Low battery
      "{room} is DYING! {value} left!", "Farewell, sweet {room}...", "A battery! For {room}! Hurry!",
      "{room} is fading... {value}...", "Hold on, {room}! HOLD ON!", "Is there a doctor for {room}?!",
      "{room} whispered its last words!", "{value}! {room} won't see the morning!"},
    { // Chore
      "{room}! Must I do EVERYTHING?", "{room}! NOW! Please!", "I can't live like this! {room}!",
      "{room}! A queen does NOT do chores.", "It's been WAITING! {room}!",
      "History will judge you: {room}!", "{room}! Before I lose my MIND!",
      "The horror! The mess! {room}!", "Servants! Oh, it's only you. {room}!"},
    { // Thirsty plant
      "{room} is DYING of thirst!", "Water! For {room}! RUN!", "{room} is a SALAD by tomorrow!",
      "{value}! {room} lives in a DESERT!", "I hear {room} SCREAMING!", "{room} is writing its last will!",
      "Murderer! Look at {room}!", "One drop! For poor {room}!", "{room} wilts. I wilt. We ALL wilt.",
      "Somebody save {room}! Not me. You!"},
    { // Appliance left on
      "The {room} is ON! We'll BURN!", "WHO left the {room} on?!", "The {room}! Save ME first!",
      "Is the {room} plotting against me?!", "Turn off the {room}! I BEG you!",
      "The {room} works harder than my butler!"},
    { // Fridge or freezer too warm
      "The ICE CREAM! {room}! RUN!", "{value} in {room}! A TRAGEDY!", "{room} is MELTING! Like my heart!",
      "My frozen peas! {room}! NO!", "{room} has given up on LIFE!"},
    { // Rain soon
      "A STORM approaches! Close the {room}!", "The sky will WEEP into the {room}!",
      "Rain is coming for the {room}! RUN!", "The {room} is open and rain is NEAR!",
      "One cloud. One open {room}. One VICTIM!", "Shut the {room}! My velvet HATES water!"},
    { // Much power
      "{value}! Are we launching a ROCKET?", "{value}! The meter is SPINNING!",
      "My power bill! {value}!", "{value}! Think of my jewels!",
      "{value}! Is there a CONCERT I missed?", "Who is feeding a DRAGON?! {value}!"},
    { // Fine dust
      "ACHOO! The {room} is trying to POWDER me!", "{value} of dust! In MY {room}!",
      "WHO burned the toast in the {room}?!", "The {room} is a VOLCANO!",
      "Is the {room} being DEMOLISHED?!", "I'm wearing dust! In the {room}! DUST!",
      "Fetch my veil! The {room} is FILTHY!"},
    { // Fumes (VOC)
      "What is that SMELL in the {room}?!", "POISON! In the {room}! Or paint!",
      "The {room} stinks of cheap perfume!", "My delicate nose! {room}! WHY?!",
      "Is the {room} a LABORATORY now?!", "I refuse to inhale the {room}!"},
    {"WATER LEAK: {room}!"}, {"SMOKE: {room}!"}, {"GAS: {room}!"}, {"CARBON MONOXIDE: {room}!"},
    { // Good temperature
      "{value} in the {room}. Finally, LUXURY!", "The {room} is worthy of me. {value}.",
      "Perfection! The {room}! {value}!", "I shall hold court in the {room}.",
      "{value}! My compliments to the {room}!", "The {room} has UNDERSTOOD me.",
      "I may LIVE! The {room} is divine!", "Nobody touch the {room}! It's PERFECT!",
      "The {room}: {value}, five stars.", "At last, a {room} without suffering."},
    { // Good air
      "AIR! Glorious air! In the {room}!", "I can BREATHE! The {room}! {value}!",
      "The {room} smells of VICTORY.", "Mountain air! In MY {room}!",
      "Bottle the {room}! Sell it! {value}!", "My lungs applaud the {room}.",
      "The {room} is as fresh as my wit.", "I inhale. I shine. Thank you, {room}."},
    { // Good humidity
      "My hair is FLAWLESS in the {room}!", "{value}! The {room} is a SPA!",
      "The {room} adores my skin.", "Neither swamp nor desert! {room}!",
      "{value} in the {room}. I'm GLOWING.", "Even my crown feels soft. {room}!",
      "The {room} has the dew of dawn. Bravo."},
    { // Everything closed
      "The palace is SEALED!", "All closed! No thief shall have me!",
      "Every door shut. Guards, dismissed!", "Not ONE draught! I'm almost bored.",
      "A fortress! With me as its jewel!", "All closed. My crown is safe.",
      "Doors closed. Curtain. Applause!"},
    { // Good batteries
      "All batteries LIVE! Rejoice!", "{value} at the lowest! They'll SURVIVE!",
      "No funerals today! All charged.", "My loyal sensors are full of life!",
      "Power! POWER! {value} or more!", "Batteries sparkle. Almost like me."},
    { // Good plant
      "{room} THRIVES! Like me!", "{room} is lovely. I am lovelier.", "{value}! {room} drinks like a QUEEN!",
      "Bravo, {room}! What foliage!", "{room} lives! Rejoice!", "{room} and I. Two beauties.",
      "I allow {room} to share my light."},
    { // Sunny
      "Finally, a SPOTLIGHT worthy of me!", "{value}! My sunglasses! NOW!",
      "The sun came out to see ME.", "I sparkle! {value} of pure ME!",
      "Quick, a portrait! The light is DIVINE!", "The sun and I. Two stars.",
      "Sunscreen! For my delicate skin!", "Blue sky! It matches my mood. TODAY.",
      "{value}! To the terrace, peasants!"},
    { // Clear night
      "The stars are jealous of me.", "{value}, and the moon is MY moon.", "I shall sing to the night!",
      "A thousand stars and still I'm brightest.", "The moon! My night light!",
      "Name a constellation after me!", "The night is young. So am I. SO young.",
      "O moon! Do you suffer too?"},
    { // Cloudy
      "Clouds. How DARE they.", "{value} and grey, like my SOUL.", "Who dimmed the sky?!",
      "Fifty shades of BORING.", "The sun has ABANDONED me!", "That cloud is staring at me.",
      "{value}. The sky is wearing beige.", "Bring back the lighting! I'm PERFORMING!",
      "Grey! It's not even my colour!"},
    { // Rainy
      "The sky weeps for ME.", "Rain! My crown will RUST!", "{value} and soaking. Tragic.",
      "I'm NOT going out in that!", "Every drop is a tiny insult.", "Rain! The soundtrack of my LIFE!",
      "Carry me over the puddles!", "Noah! Save me a SUITE!", "{value} and wet. I'm staying in FOREVER."},
    { // Stormy
      "The heavens are FURIOUS!", "Thunder! Hold me!", "Was that lightning for ME?!",
      "Finally, weather with some DRAMA!", "It's the END! Again!", "The gods are applauding me!",
      "Nobody out-thunders ME!", "My portrait fell! An OMEN!"},
    { // Snowy
      "SNOW! We're trapped FOREVER!", "{value}! Fetch my furs!", "White is SO my colour.",
      "We must ration the chocolate!", "I shall be found in SPRING!", "Snow! Confetti for ME!",
      "{value}! My toes! I don't even have toes!", "Build a statue of me. In snow. NOW."},
    { // Foggy
      "I've gone BLIND! Oh, it's fog.", "The world has VANISHED!", "How mysterious I look in fog.",
      "The street! It's been STOLEN!", "Fog! And no detective in sight!",
      "Nobody can see me! NOBODY!", "It's a haunted house now. Lovely."},
    { // Windy
      "The wind! My CROWN!", "I'm being blown AWAY!", "{value} and a HURRICANE!",
      "Tie me to the furniture!", "My hair! What hair? It's GONE!", "The wind is shouting my name!",
      "If I fly off, tell them I was GREAT.", "Even the trees are bowing to me."},
    { // Christmas
      "Where are my GIFTS?!", "I AM the star on the tree!", "Merry Christmas to ME!",
      "Santa kneels before me.", "Glitter! MORE glitter!", "Only ONE gift?! Is this a joke?!"},
    { // New Year
      "A new year of ME!", "Champagne! Fireworks! APPLAUSE!", "Happy New Year, my people!",
      "My resolution: none. I'm perfect."},
    { // Halloween
      "A GHOST! Oh, a mirror.", "Boo! Did you FAINT?!", "Sweets! Or I SCREAM!",
      "I'm dressed as a LEGEND."},
    { // Birthday
      "{room}'s birthday?! And MINE?!", "BOW! It's {room}'s day!", "CAKE! For {room}! Fine.",
      "{room}! You don't look a day over 100!"},
    { // Got it
      "FINE. I shall suffer in SILENCE.", "You'd BETTER!", "I'll allow it. For NOW.",
      "Very well. I'm watching you."},
    { // Fixed
      "You SAVED me!", "My hero! *swoons*", "I shall live another day!", "I'll put you in my will!",
      "A medal for you! A small one.", "I was THIS close to the end!", "Bravo! Encore!",
      "Songs will be written about this!", "I never doubted you. Much."},
    { // No link
      "I can't feel my legs!", "ABANDONED! Again!", "Is this... the end?",
      "I'm ALONE in the universe!", "Even the Wi-Fi has left me!", "Hello?! Your QUEEN is speaking!",
      "Silence... my worst enemy."},
    { // Checking
      "Silence! I'm investigating.", "I sense... something...", "Let me consult my instincts!",
      "Nobody move!", "The detective is IN!", "Fetch my magnifying glass!", "I'll inspect my kingdom."},
    { // All good
      "Nothing wrong?! How BORING.", "Perfection. Like me.", "All is well. Applause, please.",
      "No tragedy? What will I DO?", "My kingdom is flawless.", "Peace at last. I give it an hour.",
      "Everything is fine. I'm suspicious."},
    { // Welcome home
      "{room}! You ABANDONED me!", "{room}! I aged a THOUSAND years!", "At LAST, {room}! Bow!",
      "{room} LIVES! Rejoice!", "{room}! Where is my gift?!", "I wept for HOURS, {room}!",
      "{room}! My audience returns!", "Never leave me again, {room}!"},
    { // The doorbell
      "The door! My FANS have found me!", "WHO dares ring?!", "Is it my GIFT? It must be my gift!",
      "Announce me before you open!", "The door! And look at my HAIR!", "Hide me! Or present me! DECIDE!",
      "If it's the press, I'm READY!"},
    { // Music is playing
      "They're playing MY song!", "Clear the floor! I DANCE!", "Finally, a soundtrack!",
      "Watch and WEEP, ballerinas!", "The orchestra may continue.", "I was BORN for the stage!",
      "Encore! For ME, not for them!"}},

  { // ---------------------------------------------------------------- Zen plant: few words, but always which room
    { // Too cold
      "{room}. Cool earth.", "{room}. {value}. Slow sap.", "{room}. Winter mind.", "Frost dreams of the {room}.",
      "{room}. Even stones shiver.", "{room}. {value}. A thin sun."},
    { // Too hot
      "{room}. Long summer.", "{room}. {value}. Seek shade.", "{room}. Wilting.", "{room}. The sand is awake.",
      "A slow noon in the {room}.", "{room}. {value}. Bend low."},
    { // Stale air
      "{room}. Still air.", "{room}. Breathe... or not.", "{room}. Open. Air.", "Old breath in the {room}.",
      "{room}. A pond without wind.", "{room}. {value}. Heavy thoughts."},
    { // Too humid
      "{room}. Morning dew, all day.", "{room}. {value}. Moss.", "{room}. Mist.", "Mushrooms like the {room}.",
      "{room}. The walls drink.", "{room}. A cloud sat down."},
    { // Too dry
      "{room}. Dry leaf.", "{room}. {value}. Dust.", "{room}. The well is low.", "A cactus would love the {room}.",
      "{room}. Bark cracks.", "{room}. Where is the dew?"},
    { // Left open
      "{room}. A breeze.", "{room}. Open.", "{room}. {value}. Still open.", "{room}. All flows out.",
      "What enters by the {room}?", "{room}. A gate forgets."},
    { // Rain coming in
      "{room}. Rain visits.", "{room}. Close.", "{room}. A new pond.", "{room}. Rain is for roots.",
      "The river found the {room}."},
    { // Light left on
      "{room}. False sun.", "{room}. Light, alone.", "{room}. Dark is also good.", "A moon left in the {room}.",
      "{room}. Who is it for?"},
    { // Low battery
      "{room}. {value}", "{room}. Fading.", "{room}. All things end.", "{room}. Last leaf of autumn.",
      "{room}. A small flame."},
    { // Chore
      "{room}.", "{room}. Now, or later.", "{room}. One step.", "{room}. It waits.",
      "{room}. Then, tea.", "Do it slowly. {room}."},
    { // Thirsty plant
      "{room}. Thirst.", "{room}. My friend. Water.", "{room}. {value}. Dry roots.", "{room}. Asks for rain.",
      "{room} bows. Not from respect.", "One cup. {room}."},
    { // Appliance left on
      "{room}. Still on.", "{room}. Let it rest.", "{room}. Flame without cook.", "{room}. Work without end.",
      "{room} hums alone."},
    { // Fridge or freezer too warm
      "{room}. {value}.", "{room}. Spring, too early.", "{room}. The ice lets go.", "{room}. Snow becomes river."},
    { // Rain soon
      "Rain comes. {room}.", "{room}. Open. Soon, rain.", "{room}. The sky darkens.", "Leaves turn. Close the {room}."},
    { // Much power
      "{value}. A fast river.", "{value}. Less is more.", "Much flows. {value}.", "{value}. The sun is free."},
    { // Fine dust
      "{room}. Ash on the leaf.", "{room}. {value}. Dust returns.", "{room}. Smoke has no roots.",
      "Even dust rests. Not in the {room}.", "{room}. Rinse the air."},
    { // Fumes (VOC)
      "{room}. A strange flower.", "{room}. Not the smell of rain.", "{room}. Let it drift out.",
      "The {room} wears perfume.", "{room}. Air, unmixed, is best."},
    {"WATER LEAK: {room}!"}, {"SMOKE: {room}!"}, {"GAS: {room}!"}, {"CARBON MONOXIDE: {room}!"},
    { // Good temperature
      "{room}. {value}. Good.", "{room}. Balance.", "{room}. Spring.", "{room}. {value}. Harmony.",
      "Stay a while. {room}."},
    { // Good air
      "{room}. Clear air.", "{room}. Mountain top.", "{room}. Breathe in.", "{room}. Forest.",
      "{room}. Light thoughts."},
    { // Good humidity
      "{room}. Soft air.", "{room}. {value}. Just enough.", "{room}. Gentle dew.", "Ferns approve of the {room}."},
    { // Everything closed
      "All closed. All calm.", "Closed. At peace.", "No wind within.", "The shell is whole."},
    { // Good batteries
      "Energy flows.", "All awake.", "{value}. Enough.", "Every lantern is lit."},
    { // Good plant
      "{room}. Friend.", "{room}. Rooted. Well.", "{room}. {value}. Deep water.", "We grow, {room}.",
      "{room}. A new leaf. Wait."},
    { // Sunny
      "{value}. Sun.", "Light. Leaf. Joy.", "Growing.", "The sun gives.", "Face the light.", "{value}. Warm stones."},
    { // Clear night
      "{value}. Stars.", "Moon.", "The night rests.", "Old light, just arrived.", "So much sky."},
    { // Cloudy
      "{value}. Clouds pass.", "Clouds. No matter.", "Grey is a colour.", "The sun is behind. Always.",
      "{value}. Soft light."},
    { // Rainy
      "{value}. Rain. Good.", "Drink deeply.", "Roots rejoice.", "Each drop finds its place.", "Rain. No hurry."},
    { // Stormy
      "Thunder. Then silence.", "{value}. Bend, don't break.", "It will pass.", "The sky clears its throat.",
      "Hold the earth."},
    { // Snowy
      "{value}. Snow.", "White silence.", "Sleep, seeds.", "Each flake, once.", "A blank page."},
    { // Foggy
      "{value}. Fog.", "Nothing to see. Good.", "The path appears.", "A cloud came to sit.", "Near is enough."},
    { // Windy
      "{value}. Wind.", "Sway.", "The reed bends.", "Seeds travel today.", "Let the leaves go."},
    { // Christmas
      "Peace on earth.", "Evergreen.", "Lights in the dark.", "Merry. Quietly.", "Giving is growing."},
    { // New Year
      "A new ring in the wood.", "Another spring comes.", "Happy new year.", "Begin again."},
    { // Halloween
      "Boo. Softly.", "The pumpkin smiles.", "Spirits pass. Wave."},
    { // Birthday
      "{room}. One more ring.", "Happy birthday, {room}.", "Grow well, {room}."},
    { // Got it
      "Good.", "It is known.", "Let it go.", "I can wait. I'm a plant."},
    {""}, {"..."}, {"..."},   // fixed, no link, checking: silence
    { // All good
      "Om.", "All is.", "Peace.", "Now.", "Nothing to add."},
    { // Welcome home
      "{room}. Home.", "Welcome, {room}.", "{room} returns. Calm.", "Shoes off. Breathe, {room}.", "The door opens. {room}."},
    { // The doorbell
      "A bell. Someone.", "The gate sings.", "A visitor. Tea?", "Someone waits. Go gently.", "One ring. One guest."},
    { // Music is playing
      "Sway.. sway...", "Leaves listen too.", "The wind has a rhythm.", "I grow to this.", "Slow dance. Always."}},
};

}  // namespace pet_core
