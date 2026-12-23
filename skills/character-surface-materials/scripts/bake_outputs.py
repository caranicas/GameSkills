"""Publish finished bake maps without overwriting another invocation's output."""
import os


def publish_maps(staging, destinations):
    published = []
    for destination in sorted(destinations):
        staged = staging / destination.name
        try:
            if os.name == "nt":
                # Windows rename fails if the destination already exists.
                staged.rename(destination)
            else:
                # Staging is on the output filesystem. Link exposes the whole PNG at once.
                destination.hardlink_to(staged)
        except OSError as error:
            kept = ", ".join(published) or "none"
            raise OSError(
                f"Could not publish {destination}. Maps published by this bake: {kept}. "
                f"Choose a fresh basename for a complete retry. {error}"
            ) from error
        published.append(destination.name)
