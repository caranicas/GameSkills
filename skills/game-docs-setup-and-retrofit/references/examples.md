# Example applications

These two tabletop fixtures use fictional project inputs and supplied traces. Use the input paragraphs as the brief, then compare the result with the walkthrough.

## Startup · Bell Courier

**Inputs.** The approved brief says the player carries one parcel to the bell tower and rings the bell to deliver it. The tower should acknowledge delivery with one chime. There is no build or approved input binding.

**Request.** Set up the docs for this new game and say what can be measured about simultaneous controls.

**Walkthrough.** Choose the new-game path. Start the index with the brief as the source for the loop and the chime. Mark launch unavailable. Mark the route planned: start with the parcel, reach the tower, ring the bell and listen for one chime. Leave input and reset open. Open the simultaneous-controls row in [audit procedures](../../game-playtest-audits/references/audits.md). A measurements report records zero trials, with overlap and response unavailable. The documented chime is an expected checkpoint. Observing it still requires a build.

## Retrofit · Salvage Deck

**Inputs.** An existing launch guide says to open the tutorial save and use a pad's D-pad to highlight a crate. An accepted decision says Back closes the cargo panel once it is visible. A transcript from build 42, at 60 captured frames per second, records panel visibility at frame 100, delivered Back at 103 with the panel still visible through 114, and delivered Back at 115 with the panel closed at 116. The trace covers one physical controller run and gives no internal focus or activation state.

**Request.** Retrofit the docs and review the delayed Back response during panel entry.

**Walkthrough.** Choose the retrofit path. Link the launch guide and accepted decision in their existing locations. Add the visible disagreement to the route and attach the build 42 trace. Repeat from the tutorial save by highlighting a crate, opening the panel, pressing Back on entry, and checking the settled panel and focus after exit. The input-gap audit records one run and two delivered presses. The first has no visible close before the next press, and the second precedes the first closed frame by one frame. The capture alone cannot assign the close to either press. The 11-frame span from frame 103 through 114 is about 183 ms between sampled frames.

In review mode, compare separate reset trials with one Back press at the early and settled points and the same observation window. If the early press consistently has no response, log focus and activation state to distinguish focus routing from a transition gate. A temporary change to when Back becomes available can then be checked against the matched baseline. Estimate a small diagnostic change if those states can already be logged. Check cancellation, focus restoration and unintended commit if the candidate changes input ownership.
