"""The title screen stores a single 16 x 4 tile image starting at OBJ 384."""
def wordmark(actors, palette):
    """Convert the original SNES planar tiles to 8bpp Mode 7 tiles in place order."""
    tiles=bytearray()
    for tile in range(384,448):
        for y in range(8):
            p=tile*32+y*2
            planes=[actors[p+k] for k in (0,1,16,17)]
            for bit in range(7,-1,-1):
                color=sum(((v>>bit)&1)<<i for i,v in enumerate(planes))
                tiles.append(palette+color if color else 0)
    # The X reaches the final tile column. A partial or blank column is a bad export.
    assert len(tiles)==4096 and all(any(tiles[t*64:t*64+64]) for t in range(16,32))
    return tiles
