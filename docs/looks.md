# Backgrounds, hats and eyes

[Back to the README](../README.md)

Choose them on the pet's web page or in Home Assistant. In YAML, write the name in lower case with `_` for the
spaces:

```yaml
espet:
  background: falling_blocks
  hat: rubber_duck
  eyes: 3d_glasses
```

`Outside` follows your real weather and the time of day. Some of the others have a visitor from time to time:
wait for it!

## 31 backgrounds

![All the backgrounds](../pictures/backgrounds.png)

## 44 hats

![All the hats](../pictures/hats.png)

## 28 eyes

Glasses, masks and visors stay on during every animation. You still see its eyes move behind the glasses, the
monocle and the eye patch.

![All the eyes](../pictures/eyes.png)

To draw your own, see [Development](development.md). `tools/make_looks.sh` makes these pictures again.
