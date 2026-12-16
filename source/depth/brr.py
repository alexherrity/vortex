def compress(signal,loop=None):
    """BRR filter 1 with a block-local shift search, including quantization
    in the predictor. Coordinates are the DSP's internal signed 15 bits."""
    assert not len(signal)%16
    target=[round(max(-1,min(1,a))*13600) for a in signal]
    output=bytearray()
    prev=0
    for off in range(0,len(target),16):
        best=None
        for shift in range(3,13):
            step=1<<(shift-1)
            history=prev
            error=0
            nybbles=[]
            for goal in target[off:off+16]:
                predicted=history+((-history)>>4)
                n=max(-8,min(7,round((goal-predicted)/step)))
                history=predicted+step*n
                nybbles.append(n&15)
                error+=(goal-history)**2
            if best is None or error<best[0]:
                best=error,shift,history,nybbles
        error,shift,prev,n=best
        end=(1 if loop is None else 3) if off+16==len(target) else 0
        output.append(shift*16+4+end)
        output.extend(16*a+b for a,b in zip(n[::2],n[1::2]))
    return output,0 if loop is None else loop//16*9
