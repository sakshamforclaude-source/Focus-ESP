---
title: "Focus-esp"
github: "https://github.com/sakshamforclaude-source/Focus-ESP"
description: "A device that delivers a tiny hit whenever you scroll. This project is inspired by the Pavlov dog experiment. Behavior is learned when a neutral stimulus is repeatedly associated with another stimulus; it can eventually trigger a learned response. And as a teen who has spent most of his teenage life scrolling on Instagram, that makes the neural networks well....... more stubborn"
created_at: "2026-10-26"
total_time: "44h 42m"
---

[JOURNAL.md.md](https://github.com/user-attachments/files/34524393/JOURNAL.md.md)
---
title: FocusESP
github: https://github.com/sakshamforclaude-source/Foucs-Esp
description: A hardware and software nightmare that is probably a mistake
created_at: 2026-10-15
total_time:
---


(Larping)

Simply, the idea is:

 me watch reel → app sees me watch reel → app sends signal to ESP and closes reel → ESP shocks me (yay)

(Update: I figured out arrows.)

# October 15, 2026: First Prototype
<!-- fabricate:entry 2245 -->

**First Prototype**


Okay, so I decided to go the software side first because it's easier tbh, and I'm very lazy (and writing an entire Android application manually wasn't particularly appealing).

The original idea was to build something that could track screen time, including apps that don't appear in the normal app drawer **but appear in the hidden app drawer of CMF.** It should've had:

- Blocking Instagram, YouTube (Reels and Shorts especially)
- Pomodoro timer
- Stopwatch and breaks
- Custom schedules
- Daily homework and goal tracking
- An ESP32 connection that triggers a shock when you break a focus rule
- A minimal interface with buttons (THAT WORKS)

My setup involved Ollama for running local AI models and OpenCode as the coding agent.

Getting everything installed was, let's sayyy, adventurous.

First, PowerShell decided that it had a problem with `npm` and blocked the command. I eventually worked around this by using `npm.cmd` instead of `npm`.

Then OpenCode wasn't being recognised inside Android Studio, so I had to launch it using its full file path. Then FINALLY, I INSTALLED THE OLLAMA MODEL inside Android Studio to vibe code.

Then I used it. Oh my god, it was so, so, so good. I am not even kidding. It was the coolest thing ever. I was genuinely surprised that I could just build stuff like that. I made an initial prototype. It had six buttons that opened six interfaces. It was just a black screen and white text. Yeah, it was really great, though. I wanted the minimum interface for a while, but the only problem was that it kind of DIDN'T WORK.

A few major problems became immediately apparent:

- Screen-time tracking just wasn't working (couldn't detect anything; I've no idea why).
- It couldn't reliably block YouTube.
- It couldn't block Instagram Reels.
- It couldn't block YouTube Shorts.
- It couldn't even reliably recognise when YouTube or Instagram was open.

I realised there were actually two separate problems: identifying the installed apps so that they could appear in my app selection list, and retrieving their usage statistics. Identifying that these were two problems was only the first step; I hadn't solved either one yet.

After that, I played with Usage Access and got screen time working for normal (non-hidden) apps. My testing approach was to grant this permission, open hidden applications such as Instagram for a couple of minutes, and check whether their package names and usage durations appeared in Android's usage records. For the hidden apps, of course, that didn't work, and I still couldn't get it to record their screen time. But the test did help me identify the correct Android API and separate the app-discovery problem from the usage-tracking problem, and that got me screen time for apps that weren't hidden.

**Total time spent: 4 hours-ish**

![](https://fabricate.hackclub-assets.com/0171ba19c07e6af2e96d0bc901fe21e43fd06a270ac8038a08f3657d74d92a91/image-png/image.png)

**Total time spent: 4h**

# October 16, 2026: Yt shorts and reels
<!-- fabricate:entry 2246 -->

Then came the biggest challenge: YouTube Shorts and Instagram Reels blocking. My app was supposed to be able to block Shorts and Reels BUT THEY KEPT PLAYING idk whyy.

This meant that detecting the package name alone wasn't sufficient. I needed to identify the actual screen inside the application. To solve this, I started experimenting with Android Accessibility Services and accessibility-tree detection. The idea was to analyse the UI elements displayed on the screen and use them to identify whether someone was watching Shorts or Reels.

I also developed a more structured detection system using components like `RuleRepository`, `RuleEvaluator` and `BlockActionExecutor`. I introduced versioned detection rules (VERSION 2) and experimented with stronger detection signals, including an activity/window-class pattern called `yt_strong_activity` for YouTube Shorts. And guess what happenedd after I did: IT STILL DIDN'T WORK OMG.

I then worked on improving the detection logic. I wanted it to use multiple signals instead of relying on just one identifier, distinguish normal YouTube videos from Shorts, avoid blocking ordinary Instagram content, and handle missing or outdated accessibility information.

I also introduced confidence-based decisions (BLOCK, ALLOW and UNKNOWN), diagnostic logs and safeguards against repeated blocking actions.

I also explored browser URL detection separately.

The idea was to detect URLs such as:

- `youtube.com/shorts/...`
- `instagram.com/reel/...`

This would allow the application to distinguish between normal browser pages and restricted content using URL paths.

I then used the diagnostic logs to try to understand whether the problem was with:

1. Accessibility events not reaching my application.
2. The accessibility tree not exposing the information I needed.
3. The detection rules incorrectly identifying the content.
4. The blocking mechanism not actually executing.

Still nothing worked.

**Total time spent: 5h** (I remember starting at 2 pm and then "finishing" (quitting) around 7:15 pm.)

![](https://fabricate.hackclub-assets.com/5072342100c799356e72c529295e2900f702b77fb79bf3ca991079050172b74e/image-png/image.png)

**Total time spent: 5h**

# October 17, 2026: content restrictions working
<!-- fabricate:entry 2247 -->

While working on the content restrictions, I decided to test whether the basic app-blocking mechanism actually worked. IT WORKEDDDDD!!!!!!!!!!!!!!!!!
When I opened YouTube during a focus session, FocusESP sent me back to the home screen. When I stopped the focus session, YouTube became accessible again.
This was important because it established that at least ONE part of my blocking infrastructure wasn't dysfunctional.

The problem was now more specific: blocking an entire application worked, but identifying and blocking individual sections inside applications didn't.
I began organising app blocking into its own section rather than treating it as something that only existed inside the focus timer.

I also wanted to introduce something called **Hard Mode**.
The idea was simple:

- Start a countdown.
- Lock the selected blocked-app configuration.
- Prevent changing the blocked applications during the session.
- Prevent pausing or resetting the timer.
- Automatically unlock everything when the countdown expires.

I wanted the lock to persist even if the application was restarted.

The coding agent subsequently worked on persisted session state, frozen blocking configurations and expiry handling.
This was intended to prevent someone from simply restarting the application to bypass a hard-focus session. And I got it working beautifully.

![](https://fabricate.hackclub-assets.com/960d986599e083a1524e7474a297792cd575ffeffe54e66f1ed9c9336d8a6b54/image-png/image.png)

**Total time spent: 1h**

# October 18, 2026: UI
<!-- fabricate:entry 2248 -->

I genuinely got bored of the black backgrounds and the buttons with white text. I decided to give the coding model a prompt to make the UI look prettier, and of course, IT BACKFIRED! The application ended up with black text on a dark, dark background. Reading anything was impossible.

I then decided to move towards a blue-black colour scheme. I wanted something glossy, minimalistic, and with a polished appearance. I experimented with midnight navy, electric blue, ice blue, and cyan colour patterns. I just tried my best, BUT OF COURSE, there weren't consistent colours across backgrounds, buttons, headings, and labels. (HAHAHAHA VIBE CODING IS EASY THEY SAY)

![](https://fabricate.hackclub-assets.com/39f59fce89a4710d4367175ece66ebd810a0b5e84cd05e39449c027583d69072/image-png/image.png)


I eventually found some designs on Pinterest and Figma, made a Frankenstein of those designs, and I got it all consistent. It was looking really good.

But of course, the application was so poorly organised. The six buttons on a black background were so much better organised than that. Then I started restructuring the application.

The proposed structure was:

- Screen time
- Focus timer
- App blocking
- Content restrictions
- Schedules and goals
- ESP32

I got this idea from the tabs on Chrome, but the tabs were not at the top; they were at the bottom. Of course, I also decided that the content restrictions (Shorts and Reels) shouldn't depend on whether a focus session was running. App blocking was already separate from the focus timer, and now these should operate independently too. After figuring that out, I implemented it in the app. (And idk how it worked on the first attempt, let's gooo!) (Note: still couldn't get the Reels and Shorts restrictions to work, but I could turn on the buttons without having to start a focus session.)

**Total time spent: 3h**

# October 19, 2026: Hard mode
<!-- fabricate:entry 2249 -->

I used the application for the rest of October 18, and the parts that did work worked flawlessly (Reels and Shorts blocking still didn't, see above). It actually helped me study for a few more minutes, but I saw another practical problem. I didn't want to simply have a button that said "Block Instagram" and another button that said "Disable blocking." I wanted to make a system that made it harder to give up on restrictions impulsively.

I came up with a hard-block mechanism, separate from Hard Mode, and I used it in the focus timer too. Hard Mode locks everything until a countdown ends. This one is for temporarily disabling a restriction: if I request to disable it, the application gives me a fixed delay and a designated time, and I have to come back at exactly that time to disable the restriction. For example, if I request to disable Instagram restrictions at midnight, the application would give me a time such as 3 am. I must return exactly at 3 am to disable the restriction. If I miss the designated time, the restriction remains active.

I wanted this behaviour for all three restrictions: YouTube Shorts, Instagram Reels, and whole-app blocking. All three should work even if focus mode is off. I got the restrictions working if the focus mode is off, but still, the Instagram Reel and YouTube Shorts restriction did not work in the app. They could be turned on when focus mode is off. 

**Total time spent: 2 hours 47 minutes** (recorded with a stopwatch btw hehehe~)

![](https://fabricate.hackclub-assets.com/919cafdb2889b22f16059a6e6c2d986ff31ad3131d14514a927a8936c3bae116/image-png/image.png)

**Total time spent: 2h 48m**

# October 20, 2026: esp-32
<!-- fabricate:entry 2250 -->

Today, I started on the feature I made the app for: the ESP32 integration. Earlier, there was just the ESP32 tab, which didn't do anything. I wanted the application to send a signal to the ESP32 whenever a predefined restriction was violated. I also wanted an ESP32 diagnostic board inside the application so that I could monitor the connection and check whether the commands were being received.

Since Reels and Shorts detection still doesn't work, the signal can currently only be triggered by whole-app blocking, not by the main "watch a reel" case. I got the ESP tab working on the first try but i couldn't really test it because i don't have the hardware

I also wanted to add AI integration to the goals tab of the application (this wasn't in my original feature list), but I decided it was too difficult and not worth adding before the essentials work, so I put it off for now.

![](https://fabricate.hackclub-assets.com/6e1af0a4f0a55de2b0af38ef5fb1463e399544aad07a4c89773410b7483b0f9f/image-png/image.png)

**Total time spent: 2h**

# October 26, 2026: FABRICATEEE CAME INTO THE PIC
<!-- fabricate:entry 2330 -->

I did research on rapid hole, and it didn't result in anything fruitful. I guess it was just a procrastination method for actually starting my exams, but I made this project online on a program of Hack Club called Fabricate.

![](https://fabricate.hackclub-assets.com/39b522b7afa11791b0280cc215834c397d71170e5cab1be8ab243c7efb31a0bc/image-png/image.png)

**Total time spent: 1h**

# November 4, 2026: Hardware reaserch
<!-- fabricate:entry 2331 -->

I'm TIRED OF IMPROVING THE APP SO I DID SOME HARDWARE REASERCH TODAY (note:i had my exams so i took a REALLLLLY LONG BREAK) I found out: what do I need to make a wearable watch wristband thingy to shock me whenever I watch reels? First of all, I have to make the app work. (We will see that later) secondly, I need to buy an ESP32-C3 mini because they are really small and really great for a wristband. After studying a little bit of electronics, I found out what kind of shocking device I could make that could be safe (ig) 
oh gawd im so scared I READ SOME REDDIT POSTS THERE IS NO WAY IM DESIGNIING SOMETHING THAT SHOCKS ME NO WAYYY I DONT WANNA DIE 
I learned things about Git and GitHub, and I sent the Android focus ESP to GitHub. I also sent the journal.md file to GitHub. 
so um change of plan igggg
 spent some time thinking and researching about this, and I have another idea now. We are going to make the same device with the same ESP32 outputs, but the only thing that is going to be changed is this: instead of making the device that shocks me, I'm going to be inspired by a rubber band. See, when you stretch a rubber band and let it go, it hurts. (REVOLUTIONAYY i know) we are going to be making a device like that, so what I'm going to do is I'm going to be using a push solenoid a very small version, by the way, because I don't want a wrist device to be tall. I want it to be sleek and cool, right? That's the plan I have, to be honest. I've been thinking a lot about how I'm going to make that, and a magnet seems to be cool, but I don't know how I'm going to fit a solenoid in such a small space. I tried sketching a lot of things, but YEAH NO LUCK IG 
 I just thought about "things" for some time, and I made a model in FreeCAD. Let me tell you how it works. 
 This is a screenshot of the model in Paint. The blue part is a rigid part that is fixed. You exert a force F upward on the elastic material, and then you release the force. When you exert a force from A to B, some mechanical or elastic energy is stored in the body, and then you release it, and the force goes to the hand. I'm so smart I tried using a pen, you know like the back of the pen I fixed it to the table with the help of a tape, and then I pulled the pen up and then I released it. So much impulse was generated.

![](https://fabricate.hackclub-assets.com/71fda81f70fcefdb5d951125ce85ec035aa975b7a400a79a2f48ce28b79de323/image-png/image.png)

 and letssss gooooooooooooo
Now the only that is left is to - Determine if 3D-printed plastic material is elastic enough for the prototype to work.
- Write the code for the ESP32.
- Fix focus ESP and make it better to detect if it works for YouTube Shorts and Instagram Reels.
 - model the wrist band completely inside of free cad 
and it will be done YAYAYAYYAYAYAYYAYAYAAYAYAY time to make focus esp better

**Total time spent: 2h**

# November 7, 2026: QWEN
<!-- fabricate:entry 2349 -->

now, um I kind of procrastinated for the last few days on making focus ESP better because vibe coding isn't exactly appealing. But see, I have a plan. What I'm going to do is:

1. I'm going to go on GitHub and search up short blockers.
2. I'm going to test a few of the short blockers and the blocker that works 
3. I'm going to clone the git inside of my focus ESP and find out how it makes and how it blocks shorts.
4. I'm going to copy the feature and put it into focus ESP
I kinda feel like mark zukerberg rn
 I found a GitHub repo of a short blocker that actually works. I tested it on a YouTube short, and it works. I tested it on my hidden Instagram, and guess what? ITTT WORKSSSSSSS LETSSSSS GOOOOO https://github.com/atick-faisal/Shorts-Blocker
NO this has a problem too. The YouTube Shorts work fine, but Instagram does not. It blocks everything: it blocks stories and messages. Not workable ARGH ill implement the youube feayure anyways
I HATE ai models Basically, what happened is I opened up my Android Studio. I launched QWEN, whatever the model was, and I got the repository. I gave him instructions, and it just said "no" for some reason. I think I have the screenshot here, but I don't know. I uploaded it on my Instagram story too. It just said no, and it was so stupid.

Then I was like, "I'll download a big model." I downloaded GLM 4.7 Flash, a 19 GB model, and when I tried to run it, it didn't run. Now I'm downloading Qwen 2.5 Codex. With 7 billion parameters, I have 6 GB of VRAM. I don't know why I'm downloading a bigger model again. I spent an hour of my life waiting for GLM 4.7 Flash to download, and it was just a waste to download. Now I just wasted 19 GB of storage and an hour of my life.

No worries, the Qwen 2.5 is loading, and then we will start the "work" again
I cloned the repo inside my FocusESP folder and opened OpenCode in Android Studio with Qwen 2.5 Coder 7B. I gave it a prompt to reverse engineer the repo. And it just... didn't do anything?? It kept trying to "load a specialized skill" called explore over and over and over and OVER. I stopped it and gave it a simpler prompt (no skills, no subagents, just read the files). Then it tried to READ THE ENTIRE FOLDER as if it was a file.OFCCCC

I exited OpenCode, went to the actual Local terminal and ran it myself, and FINALLY the files showed up. The repo was cloned properly the whole time, it was just AI BEING AI

Then I tried to make it do the real task and it made up a path that mixed both projects together (./FocusESP/app/src/main/kotlin/dev/atick/...). Those are two different projects!!!! I was so done at this point. I told it the exact paths and it said "Understood" and then did nothing.

I tried so many things after that:

- Switched to Qwen 3.5 4B (the model that I already had). It ALSO just printed the commands instead of running them.
- Searched for the problem and found a GitHub issue that is literally my exact problem (Windows 11 + Ollama + Qwen 2.5 Coder 7B + OpenCode, prints {"name":"glob"...} as text). It was closed without a fix lol.
- Tried `npm install -g @opencode/cli` to get OpenCode V2 and PowerShell blocked npm (scripts are disabled, again). So I downloaded the Windows zip of OpenCode instead and it launched (version 2.2.6!). But it was running from the opencode folder in Documents and not from my project, so that was useless for now.
- Spent a whole hour of my life on this. Honestly I was SO frustrated.

THEN I just tried something dumb. I stayed on OpenCode 1.19.0, typed /models, scrolled down, picked DeepSeek V4.1 Flash, set it to high, and pasted the integration prompt. AND IT WORKED?!?! HAHAHAHAHAA


While I was fighting the AI I also read the actual code of the blocker myself in the terminal (YouTubeShortsDetector.kt, ShortFormContentBlockerService.kt, AndroidManifest.xml). And it's SO simple!!! I was way overcomplicating it last time with all the confidence scores and activity classes and stuff. What it actually does:

- It's an accessibility service that listens for window changes and content changes
- It looks through the accessibility tree (BFS, max 120 nodes) for a view id that has `reel_progress_bar` in it
- If it finds it, it does GLOBAL_ACTION_BACK
- There's a 1.5 second cooldown so it doesn't spam

THAT'S IT. That's the whole thing. I spent like 3 days on it and the answer was one resource ID, lol. Also noticed that the docs say it checks if the element is visible but the code doesn't actually do that. So I told DeepSeek to not blindly copy it.

I gave DeepSeek a good prompt with all this info  It made YouTubeShortsDetector.kt, plugged it into my existing service, and used my existing ActionGate. Gradle build passed and the unit tests passed.

I put the APK on Google Drive, installed it on my CMF phone, and turned on the Shorts restriction with focus mode off. IT WORKS REALLY REALLY WELL.
(
Only problem: when it blocks a short, the video goes into a tiny floating window .  its because I was sending the user to the home screen. So I made a new prompt: for Shorts, use BACK instead of HOME, and then show a full-screen overlay (TYPE_ACCESSIBILITY_OVERLAY, so I don't need any extra permission) with a message that I can customize in the Content Restrictions screen. TESTEDIT AND IT WORKEDD
I dont remember if i told this but when i tested the repo yt shorts were fine but reels werent the app was blocking messages, stories ALL OF IT 

So ofc I wanted ALL the info from the repo's Instagram detector, so I ran a big batch of terminal commands to print every file (InstagramReelsDetector.kt, the interface, the service, the preferences, the config) and searched for all the instagram stuff. And I found WHY it blocks stories and DMs:

- Condition 1: `clips_tab` is selected -> block (this one is fine)
- Condition 2: if there is NO `feed_tab` found -> block. THIS IS THE PROBLEM. Stories, DMs and fullscreen stuff also don't have the feed tab, so it blocks them
- It also only scans 10 nodes, so it can miss stuff, and the dev even says `clips_viewer` is used for ALL video content

So the rule I made for DeepSeek is: positive evidence only. No evidence != Reels. I'd rather it miss a Reel than block my messages.

DeepSeek built InstagramReelsDetector.kt, removed the broad Instagram rules in my app (the activity name and clips_viewer ones, those were way too broad), and reused the overlay. 143 tests passing. But when I looked at the result there were two problems:

1. A truncated (incomplete) accessibility tree could still be marked as Reels and blocked
2. The tests for Stories and DMs didn't include the selected clips_tab, so they weren't actually testing the hard case

I sent a correction prompt and it fixed both: truncated tree is now ALWAYS ambiguous (never blocks), and there are new tests for story + dm with both reel signals (they give AMBIGUOUS, not block). It also lowered the confidence from 0.9 to 0.6 and documented what is known and what is just a guess. Now 145 tests pass, 0 fail, build successful.

Then i uploaded the apk into my phone AND THE MOMENT OF TRUTH it didnt work ofc HAHAHAHA IVE NO IDEA WHY
But then I looked at the diagnostics screen in the app (the thing I made for exactly this, past me was smart) and this is what it said:

- Capture: pkg=com.instagram.android, nodes=36 (truncated)
- Signals: `clips_tab:selected`, `clips_viewer`, `feed_tab:pre...`
- Decision: UNKNOWN, conf=20%
- Reason: "Incomplete accessibility tree; Reels cannot be confirmed safely."
- Pipeline log full of `ENFORCE DETECTION_UNKNOWN`

So the detector DID find both signals on a real Reels screen. It just refused to block because the tree was marked truncated. That is MY safety fix from earlier (the "truncated tree is always ambiguous" thing, issue 1). I made the detector so careful that it couldn't do its job. The irony is spectacular and I'm not even mad, it's kinda funny. At least now I have real evidence of what my phone's Instagram exposes instead of guessing.

**The plan 

- find out why the snapshot says 36 nodes (truncated). Is it a node limit, a depth limit, or something else? NOT guessing this time, DeepSeek has to actually check
- make the Instagram detector read the live accessibility tree directly (it already has a bounded BFS) instead of only trusting the already-truncated snapshot
- new rule: selected `clips_tab` + `clips_viewer` + no Story/DM evidence = block, even if the snapshot was truncated, as long as the live traversal found the signals itself. If the tree is truncated and the evidence is incomplete or conflicting, still UNKNOWN. I'm NOT deleting the safety check, just making it smarter
- `feed_tab` being present is not a reason to allow, and it being missing is not a reason to block (that was the original repo's bug)
- don't touch YouTube Shorts, it works
- regression tests on the real decision path, then build

I sent DeepSeek the bug-fix prompt for this. AND TADAA IT WORKSSSSSSSS LETS GOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO the reels are blocked the stories and messages stayyy intact YAYAYAYAYAYYAYAYAYAYAYAYAYA

![](https://fabricate.hackclub-assets.com/f2a0b24258e27cfbb67aeb0497381cd89a0d8c3d1d7e7cfce2c41a02aec2f074/image-png/image.png)

**Total time spent: 5h**

# November 8, 2026: THINKING
<!-- fabricate:entry 2393 -->

After thinking a lot about how the mechanism should work, I came up with a great idea.

I noticed that my earlier design looks eerily similar to a bobby pin. SO THAT IS WHERE WE GOT THE INSPIRATION FROM!

When you take a bobby pin, stretch it to a length, L, and release it, it returns to its original position. IT KIND OF HURTS!

SO I thought a lot, and for the mechanism of the click, I imagined a rotating platform with a plastic piece that slowly increases in length (so that the piece doesn't stop or go over the bobby pin). It slides under the bobby pin and lifts it to L. When it's time to release it, the plastic piece rotates and lets the bobby pin fall onto the skin or something, which will hurt.

GAWD, WHY IS THIS SO HARD TO EXPLAIN? LET ME MAKE A SKETCH.

EXACTLY THAT.

![](https://fabricate.hackclub-assets.com/23bfbaf4637805a89dd0150405ae9410d25b2db4bc31e2a93a4c4cdb65314dcd/image-png/image.png)
So i learnt CAD IN FREE-CAD FOR ABOUT AN HOUR

**Total time spent: 30m**

# December 10, 2026: PCB design learning and trying(im awful at titles)
<!-- fabricate:entry 5856 -->

## December 10 2026:

![](https://fabricate.hackclub-assets.com/78fd11f6c9f1bbf71e1a27f4b29b2ab96616cd21b89c5d909ab8594f8c5c8b99/image-png/image.png)
![](https://fabricate.hackclub-assets.com/ee1a7c076be8077c8414b4d36ed26fbec19f741ac0c59c5f74669e6d95fc6aab/image-png/image.png)
***"After procastinating for about 4 weeks on] this project ive realised making the boobby pin structure is HARD really hard during the month I TRIED MY BEST to think of the design to you know make the project but yeah so came up with another solution. I will make changes in the Android app later, but when there's a signal into the ESP32, there will be a coin vibrating motor and a buzzer. They will buzz and vibrate at the same time to be as annoying as possible. If I use Instagram Reel or something, till I close Instagram Reel, the buzzer will buzz, and it will vibrate. That is what I'm going to do. Today, I promise to make a PCB(i've no idea how to do so), make a cad design for the 3d model (that is not tooo bulkyyy)and looks good and SUMBIT THIS peice of procastination once it for all OKAY MAYBE NOT TODAYY ill give myself a week that seems fair BUT IVE TO LEARN PCB DESIGNING TODAYYYYY ITSELF AND MAKE A PCBB .AND YES OBVIUOSLY I decided all this at 7 p.m. HAHAHAHAHHAAH"***

i kinda said that 2 days ago Its not like i procastinatedd lemme tell you what i did 

The first problem was that I genuinely had no idea what skills I needed. I knew what a PCB was, I knew what a transistor was (sort of), and I had used a few electronic components before, but designing an actual PCB was a completely different thing.
I asked ChatGPT what I needed to learn to design a schematic and then convert it into a PCB.(and to no suprise it was so muchhh)
The plan was to use KiCad.(BEACAUSE IT SOUNED SO COOL)
The initial architecture was:

- ESP32 development board as the controller.
- Vibration motor for haptic feedback.
- Active buzzer for sound.
- Transistor/MOSFET driver to control the outputs.
- Flyback diode to protect the motor driver.
- Resistors for the switching circuit.
- Battery to power the device.
I also learned about the difference between a schematic and an actual PCB.? all of that nerd things
AnywayS, I made a learning plan instead of watching a 12-hour KiCad tutorial and pretending that I was being productive.
The idea was to learn each feature immediately before using it. (A REALLY REALLY BAD IDEA SO LIKE I WATCHED A TUTORIAL ON KICAD GOT INTIMIDATED BY IT AND QUIT)
HAHAHAHA
Next day in school i got a lot of free periods so i decided to be a loner instead of playing "MAFIA" for the entire dayyy
I found a good tutorial and i decided to copy the entire thing basically step to step and i understood how the process works
Then i reaserched on what components to use (and YES BY REASERCH I MEAN ASKING CLAUDE)
decided on Seeed XIAO ESP32-C6 etc etc
Then i got tired and i slept
SO TODAYYYYYYYYYY was the dayyyy i decided to do my best 
IN SCHOOL I WAS DESIGNING THE SCHEMATIC ANDDDDDDD ME BEING THE GENIUS I AM THOUGHT that i cant overlap wires so i spend A HEAVYY AMOUNT OF TIMEEE JUST THINKING TO MAKE THE SCHEMATIC
once i made it i sent it to chatgpt (I WAS SO SO SO PROUD OF MYSELF ) BUTTT GUESS WHAT 10 ERRORS then after like 3 hours of sorting and adding components I FIGURED OUT U CAN OVERLAP WIRES arghhh then after some more debugging i made the gernal schematic THEN IT WAS TIME TO Put actual components in it 
Initially, I was looking at the ESP32-C6 module footprint, but then I realised that I was using the wrong thing.I wasn't designing a bare ESP32 module. I was using the Seeed XIAO ESP32-C6 development board.This meant that I needed the actual Seeed XIAO ESP32-C6 schematic symbol and footprint, not a generic ESP32-C6 module footprint.I went looking for Seeed's official KiCad libraries.AND THEN KICAD DECIDED TO MAKE MY LIFE DIFFICULT.
I was selecting the wrong directory level while trying to import the libraries. I was basically pointing KiCad towards the folder containing the library rather than the actual library file.
After figuring that out, I managed to get the correct library loaded.
The footprint I needed was:
`Seeed_Studio_XIAO_Series:XIAO-ESP32-C6-SMD`
This was important because the XIAO has a very specific physical layout. Its pads, dimensions, USB-C connector and antenna location all need to match the real board.
I also learned that using a development board doesn't mean that I can completely ignore its antenna. AND THATTTT ANTENNAAAAAA COMES TO PLAYY A BIG PART LATER then i saw MY SCHEMATIC IS WRONGG AND IT WAS ALWAYS THE STUPID TRANSISITORS SO I DECIDED TO LEARN IT (I was using a NPN transistor before the motor and the buzzer btw )
After exactly 1 hour and 29 minutes i figured it out (i timed it )
THEN CAME FINDING THE FOOTPRINTS FOR THE LOVE OF GOD I COULDNT find a good small active buzzer So i "simplfied" the project and removed the buzzer
The selected vibration motor was:
**Vybronics VCLP1020B002L**
Its specifications were approximately:
- Diameter: 10 mm.
- Thickness: 2.1 mm
- Rated voltage: 3 V.
- Maximum operating voltage: 3.5 V.
- Rated current: 30 mA.
- Maximum startup current: 80 mA.
I also needed a suitable MOSFET. I looked at the DMN2058U initially, and eventually moved towards the AO3400A. And the diode i selected was Nexperia PMEG2010ER
Now I encountered another problem. I couldn't find a proper footprint for the vibration motor.I kept asking GPT whether I needed to create a footprint for the motor itself
Eventually, after a embarrassing amount of time I understood that the motor was not going to be soldered directly onto the PCB. It had two flexible wires, and the motor itself would be mounted separately inside the enclosure.So I didn't need a footprint representing the entire motor.I needed a physical connection for its two wires. So i decided to use a two-pin connector.
I added a generic two-pin connector symbol, `Connector_Generic:Conn_01x02`, to the schematic and connected it to the two motor terminals.
The actual motor symbol remained `Motor:Motor_DC`, without a PCB footprint.
The connector would receive the footprint. and after a lot of reaserching I selected a JST-SH connector for the motor. The intended footprint was:`Connector_JST:JST_SH_SM02B-SRSS-TB_1x02-1MP_P1.00mm_Horizontal`It was a two-pin, 1.0 mm-pitch connector. REALLY BIG CONNECTOR BTW. Now the circuit itself needed to be corrected.I was using the AO3400A as a low-side switch.
At this stage, I had also added two resistors.
R3 was the series gate resistor , while R5 was supposed to be the gate pull-down resistor.
BUT I MANAGED TO PUT THE PULL-DOWN RESISTOR IN THE WRONG PLACE.i NAMED them "transistor save" and "transistor drain"
The two resistors were:
- R3: 330 Ω.
- R5: 100 kΩ.    
I calculated the 330 Ω value using Ohm's law:
$R=\frac{3.3}{0.010}=330\ \Omega$   
For the 100 kΩ pull-down:
$I=\frac{3.3}{100000}=33\ \mu A$  
I then had to choose footprints for both resistors.
I selected the 0603 hand-solder version:
`Resistor_SMD:R_0603_1608Metric_Pad0.98x0.95mm_HandSolder`
This footprint has larger pads than the ordinary 0603 footprint, making it easier to solder manually. Then another mistake appeared during my conversation with gpt : the motor was connected directly to battery positive, BUT A FULLY CHARGED LIPO BATTERY CAN REACH 4.2 V, and my motor's maximum operating voltage is 3.5 V, so I had been quietly planning to overvolt the one component I'd spent the evening carefully choosing. I looked into using the XIAO's regulated `3V3_OUT` supply instead, and was initially confused because I thought this meant connecting the motor directly to the ESP32, AND IVE EBEEN WARNED ABOUT TJHAT SVERAL TIMES
then after a bit of reaserch the motor moved to `3V3_OUT`, the MOSFET kept doing the switching, and everyone was happy.t 10:56 PM I looked at the schematic and declared it FINISHED. I was so proud. I was so wrong. THE FLYBACK DIODE WAS BACKWARDS. Pin 1 is the cathode and pin 2 is the anode, and I had wired them the other way OBVIOUSLYYY.Then came THE BATTERY. I wanted the Adafruit 1578, but getting it in India looked like it would require a small miracle, so I compared the SafeLith 602535, NS Smart 500 mAh, HONCELL HCP602535ZC, KP-402535, Probots 502248P and the Adafruit again, as if it would suddenly become available out of guilt. I ended up with a 5 mm Probots 500 mAh LiPo, 51 × 22 × 5 mm, with a protection circuit that the seller CLAIMS exists (I am choosing to trust a product listing, which is a sentence that has never ended well for anyone). The listing also recommends a 0.2C discharge rate, about 100 mA, and I still don't know the actual peak current it can handle, so right now there's a real chance my battery faints the moment the ESP32 turns on its Wi-Fi
In the schematic I split it into BT1 for the battery and J2 for the connector, filled BT1 with every spec I could find, and left its footprint empty ON PURPOSE, making it the only intentionally empty thing in this whole project. J2 became a JST-PH `S2B-PH-SM4-TB` with a 2.0 mm pitch, which is different from the motor's 1.0 mm JST-SH, because apparently every connector in my life needs its own personality. AND THEN, AT 2:02 AM (a very normal and healthy time to be doing this), I PRESSED F8. AND IT DIDN'T WORK. Two reasons: BT1 had no footprint, which was the point, and KiCad couldn't find the XIAO library AGAIN, which was not the point. After fixing the library path and telling KiCad to leave the battery alone, I pressed F8 again and got ZERO WARNINGS. ZERO ERRORS. I would like to frame that report. All seven footprints showed up in PCB Editor: the XIAO, the AO3400A, the diode, "transistor save", "transistor drain", the motor connector and the battery connector. I HAD A PCB.. Well, I had seven components floating in a void but like thats a pcb 
THENNN I started arranging the PCB components, and after being very proud, I sent that image to ChatGPT, and it absolutely humiliated me, saying I had to make way for the antenna.  REMEMBER WHEN I SAID THE ANTENNA WOULD PLAY A BIG PART LATER? THIS IS LATERAfter actually checking where the antenna was (bottom right, with USB-C facing up), I moved the XIAO to the edge, gave the board an L-shape with proper recesses, made sure the USB-C port and battery cable could actually be reached, and checked it in the 3D Viewer, where it looked like a real thing for the first time. then after a bit of work i slept. then YES i woke up At 1:35 PM and immediately got to work  I opened the board again and finally admitted what I said earlier: THE MOTOR CONNECTOR WAS WAY TOO BIG. For a wristband. So I got rid of it and decided to solder the motor wires straight onto two pads, which meant making my FIRST EVER CUSTOM FOOTPRINT. I was going to use through-hole pads, until I actually checked the motor manufacturer's drawing and found out the dimensions I'd been about to use were basically vibes. So I made two rectangular SMD pads, about 1.2 × 2.0 mm, 2.5 mm apart, and named the footprint `feet:vibrator` (SO PHUNNY) Considering I'd already named my resistors "transistor save" and "transistor drain", nobody should be surprised, and I will not be taking . I later renamed it `FocusESP:Motor_Wire_Pads_2x_P2.50mm` so it sounds like a grown-up made it. AND IT WORKED. Then I decided the motor pads should go on the back, changed the solder mask to the back, forgot to change the actual copper, and ended up with pads dressed for the back but living on the front. I fixed that, thought about how the motor would actually sit in the wristband. So I undid everything I had just done, which honestly sums up the entire day. At 4:57 PM I had a small crisis  specifically about which ground the motor was using, and I asked a question I already knew the answer to, so I'm not going to talk about it. I did rewire the MOSFET Source to the XIAO's GND to make routing cleaner, so it wasn't a total waste. At 5:20 PM I ran ERC and showed the report to Gemini: 19 errors, one from a duplicate battery symbol and eighteen from unused XIAO pins, which KiCad was very upset about. No-Connect flags calmed it down. At 5:44 PM I added a ground copper zone on the back, pressed B, and i didnt wanna make the pcb boundry so i made a big ahh rectangle around it I thought I had invented a copper leak. It gets clipped to the board edge. It was fine. . At 5:56 PM I ran DRC for the first time and got 34 VIOLATIONS, . Copper too close to the edge (0.365 mm when it wanted 0.5 mm, so close yet so far), silkscreen on top of pads, text too small, a dangling track, isolated copper, AND my brand-new motor pads were on the back copper layer while their tracks were on the front, so they weren't connected at all.  I moved the pads, rerouted everything and ran DRC(2): ZERO ERRORS, 32 warnings, and one dangling track that was 0.0662 mm long. ZERO POINT ZERO SIX SIX TWO MILLIMETRES. I spent longer trying to click on it than I spent learning transistors. Then DRC(3) brought back FOUR ERRORS because the pads had somehow gone back to the back layer, so I fixed the footprint AGAIN, and DRC(4) gave me ZERO ERRORS again with 31 warnings, 12 of which were isolated copper. I set `Remove islands` to `Always`, refilled, and NOTHING CHANGED. KiCad just looked at me. The setting was already on. The problem was what the zone was actually connected to, which is not something you want to find out at 7 PM. I deleted the front ground zone (THE ZONE, NOT THE WHOLE FRONT LAYER, I AM NOT THAT GUY) and DRC(7) came back at 7:38 PM with 0 errors and 20 warnings, which is a huge improvement and also still 20 warnings. THEN I SPENT ALMOST 4 HOURS TRYING TO SOLVE IT I COULDNTT SO I JUST GAVE UP CHATGPT TOLD ME TO DO SOMETHING THAT CREATED LIKE 24 MORE ERRORS and yeah i quit idkkkk no pcb design nowwwwwwww  Remember when I gave myself a week to make the PCB, the CAD model AND submit the whole thing? HAHAHAHAHAHA. . But two days ago I didn't know what a footprint was, and now I've made my own (named `feet:vibrator`), turned a schematic into an actual board. I STILL HAVE TO FINISH THE BOARD. BUT HOLY . THAT WAS A LOT OF ELECTRONICS.

**Total time spent: 11h**

# December 15, 2026: Improved the pcb
<!-- fabricate:entry 6405 -->

so i kinda tried the problem again turns out u've to add power symbols or somehting in the schematic so that is exactly what i did (i waas watching the tutorial again that i watched to use ki cad and i found out that)
![](https://fabricate.hackclub-assets.com/8e6ab9e9664beee2d6a127690559ceb7932dbad0965df9c780f9f8a1b3604ee6/image-png/image.png)
after thatttttt i re-routed the pcb and instead of the 80 millions errors like before about isolated copper fill

![](https://fabricate.hackclub-assets.com/fdffb38ddc5bd71108080dd8e9dc269a703be40b799cbf7b37817beb34ec8565/image-png/image.png)
i just got 1 and yea then i re-organised the pcb from this 

![](https://fabricate.hackclub-assets.com/bb69ad301c6d3db240b401b55364f5b07e23f9205e5e64fc136152afb341b48d/image-png/Screenshot%202026-12-15%20215254.png)
to this 
![](https://fabricate.hackclub-assets.com/33ed31526874bcca23f064eaefa4367d48db8d019026d5e61ce1c989cbfca853/image-png/image.png)
that too with almost no significant errors
![](https://fabricate.hackclub-assets.com/8c784d0cd36e01e8f683701b5f051f2cfdd16956a6ea5e3546cad1a4996df1f9/image-png/image.png)
and yeaa now we will design the orignal 3d model for the watch face thing and im thinking of adding the electricity idea back idk if i will and yeaaa byee

**Total time spent: 2h**

# December 16, 2026: Cad files
<!-- fabricate:entry 6574 -->

worked on the cad files...hate them. The watch is really bulky with about 40*30*16 as its volume. ARGH and lowkey losing hope of completeting this project tbh

![](https://fabricate.hackclub-assets.com/8d0bb815d996e11b08b1b499acbde03fea9dda3eaa50adfbf120afe4cc9cedd2/image-png/image.png)

**Total time spent: 2h 6m**

# December 19, 2026: BOM
<!-- fabricate:entry 6935 -->

I Just read a few more projects and their journals were so small im really sorry for whoever is reading thiss ill keep them as short as i can from now on. But yeah its been 66 days since i started this project and ive been losing losing hope slowly DONT get me wrong i didnt think this would be easyy but its that when u do the same boring things again and again it kindaaa makes u bored and that is what happened today i was making a lid design for my focus esp watch And omg i re--changed the watch design like 3 times untill i decided the first one was good and yeaaaa then something happened with the screws and it was my last straw I dont wanna redesign the sameeee watvh again and again so ill just solder everything to the pcb then test it and then make it work. I decided that I will buy lots of cases until I find the perfect one. First, I'll buy one that is like 14 inches in depth. Then, if it's less than 16 inches, until I redesign and make a case that is worth making in metal, because I want my watch to be really, really premium then, after giving up on the CAD design, the next thing I did was find components and generate the BOM. The battery that I initially decided on was 5 mm. I could not find it anywhere. I had to join a waitlist on a website, so I kind of did not do that. I decided on a 6 mm one that I found on Amazon.

After that, I could not really find the MOSFET and the diode that I wanted, so I found their alternatives and did that. After that, I made an Excel sheet of the bill of materials, then I gave it to ChatGPT, and it made it. I said it to make it better, and then it did it. And then I started putting everything into GitHub, and when I synced up the bill of materials, it had an error, that is "The total row in your file says 6262.64, but the rows add up to 11667.94. Fabricate works the total out from the rows" told ChatGPT to fix it, and that's all for today. 

![](https://fabricate.hackclub-assets.com/0527ed099e376aa36c46e93aaf9284edabe3bc48115c450cd7a04483b6c197e4/image-png/image.png)
also updated the readme of my github..also yeah whoever is the rewiwer PLEASEEEE HELP ME OUTT i alsoo made a step filee for fabricate i didnt have the actual models for the electronics so i used geometric shapes as placement holders for the actual components ALSO UPLOADED THE FIRMWARE updated the README file with the schematic screenshot, the PCB screenshot, and the BOM table screenshot. I asked ChatGPT to generate an image of how the project would look when it is finished, and it generated it. I then uploaded it into my repository. 

![](https://fabricate.hackclub-assets.com/7339ebade2c2585c75c05e17cb2785f16ecaee3d8cdf35a702ffc850b192937f/image-png/FocusESP%20V1%20Open-Top%20Wearable%20Prototype.png)

**Total time spent: 3h 18m**
