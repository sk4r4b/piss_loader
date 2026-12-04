piss-loader
===========

<img src="res/mannekenpis.png"/>

*Patching IAT Super Swagg - weaponizing chrome native communication - not to be confused with pisloader that obviously uses dns because it just has one s*

> [!CAUTION]
> Understand that this is first a PoC it is not functional operationally. This is
> mainly a case study for you to then learn/research the individual techniques on your own
> and reimplement this on your own. For example: I used this with my custom reimplementation
> of CRT so printf arguments won't match one to one normal printf because I want to <3

I like the mannekenpis and to celebrate Belgium culture he is the maskot here thanks
to this super vibe generated image `<3`.

Read the write-up [here](https://leosmith.wtf/blog/weaponizing-chrome-native-messaging.html).

The main target for this project in my head where process based firewalls. In some
cases random `.exe` cannot connect to external websites whereas chrome can. Chrome
can execute a `.exe` and communicate with it via it's native protocol which got me
thinking could we not just patch the IAT of a `.exe` that is trying to connect to
the internet and "translate" the network data into this chrome protocol, so that
we can offload the network stack over to chrome and bypass the process based firewall.
This is exactly what piss_loader does to a exe.

## Attack chain diagram
```text
┌──────────────────────────────────────────────────────────────────────────┐
│                 PROCESS-BASED FIREWALL — allowlist mode                  │
│                                                                          │
│    BLOCK unknown exe ──> internet   ✗ no sockets exist, rule never fires │
│    ALLOW chrome.exe  ──> internet   ✓ every C2 byte rides this rule      │
│                                                                          │
│    ┌────────────────────────────────────────────────────────────────┐    │
│    │                      piss_loader.exe                           │    │
│    │   unknown exe · no winsock imports · zero sockets              │    │
│    │                                                                │    │
│    │   1. agent PE — the whole executable, embedded as bytes        │    │
│    │                      │                                         │    │
│    │                      v                                         │    │
│    │   2. manual map      alloc · sections · reloc · SEH · TLS      │    │
│    │                      │                                         │    │
│    │                      v                                         │    │
│    │   3. IAT fixup — three imports get rewritten:                  │    │
│    │         connect ──┐                                            │    │
│    │         send    ──┼──>  stdin/stdout JSON frames               │    │
│    │         recv    ──┘                                            │    │
│    │                      │                                         │    │
│    │                      v                                         │    │
│    │   4. the mapped agent calls connect/send/recv,                 │    │
│    │      believing it talks winsock to the C2. It never            │    │
│    │      opens a socket — nothing for the BLOCK rule to block.     │    │
│    └────────────────────────────────────────────────────────────────┘    │
│                                  │ stdout ──> {"d":"<b64>"}              │
│                                  │ stdin  <── {"c":"ip:port"}            │
│                                  │ (chrome native messaging framing)     │
│                                  v                                       │
│    ┌────────────────────────────────────────────────────────────────┐    │
│    │                        chrome.exe                              │    │
│    │   allowlisted process — owns every real network call           │    │
│    │                                                                │    │
│    │   ┌────────────────────────────────────────────┐               │    │
│    │   │      browser extension                     │               │    │
│    │   │                                            │               │    │
│    │   │  5. translates JSON frames into real       │               │    │
│    │   │     network calls: sockets, TLS, headers   │               │    │
│    │   │     chrome.exe makes the connection        │               │    │
│    │   │                                            │               │    │
│    │   │  6. traffic is indistinguishable from      │               │    │
│    │   │     the browser's own browsing             │               │    │
│    │   └────────────────────────────────────────────┘               │    │
│    │                                                                │    │
│    │       ALLOW rule carries it out:                               │    │
│    └────────────────────────────────────────────────────────────────┘    │
│                                  │                                       │
└──────────────────────────────────┼───────────────────────────────────────┘
                                   │
                                   v
                        bridge teamserver (C2)
```

## Screenshot
<img src="res/full_circle_running_on_windows.png"/>
<img src="res/bridge_side.png"/>

## Project structure
The main thing that will be interesting to you reader is clearly the loader that
is located in `src/` but you can also view the extension and the bridge that I used
on the test program inside of `exe/`.

> [!NOTE]
> The extension is 100% vibe coded same for the python bridge server that receives
> the fetch requests from the extension. I could've coded them but honestly this
> project was more for me to learn PE loading and IAT patching so I focused on that
> while glm-5.3 crapped out the extention and the brdige python server for me.
