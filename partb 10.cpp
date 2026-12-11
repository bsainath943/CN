ns prog1.tcl
#File : prog1.tcl
        set ns[new Simulator] set nf[open prog1.nam w] $ns namtrace -
    all $nf
        set tf[open prog1.tr w] $ns trace -
    all $tf
        proc finish{}
{
    global ns nf tf
            $ns flush -
        trace
            close $nf
                close $tf
                    set drops[exec awk { $1 == "d" {count++} END{print count + 0} } prog1.tr] puts "The number of packet drops is $drops" 11 if { [info exists::env(DISPLAY)] }
    {
        if
        {
            [catch {exec nam prog1.nam & } err]
        } {
            puts "Optional viewer unavailable: $err"
        }
    }
    exit 0
}
set n0[$ns node] set n1[$ns node] set n2[$ns node] $ns duplex - link $n0 $n1 2Mb 10ms DropTail $ns duplex - link $n1 $n2 1Mb 10ms DropTail $ns queue - limit $n1 $n2 10
#TCP traffic from node 0 to node 2
    set tcp[new Agent / TCP] $ns attach -
    agent $n0 $tcp
        set sink[new Agent / TCPSink] $ns attach -
    agent $n2 $sink
        $ns connect $tcp $sink
            set ftp[new Application / FTP] $ftp attach -
    agent $tcp
#CBR / UDP traffic from node 1 to node 2
        set udp[new Agent / UDP] $ns attach -
    agent $n1 $udp
        set null[new Agent / Null] $ns attach -
    agent $n2 $null
        $ns connect $udp $null
            set cbr[new Application / Traffic / CBR] $cbr set packetSize_ 100 $cbr set rate_ 1Mb $cbr set random_ 0 $cbr attach -
    agent $udp
        $ns at 0.5 "$ftp start" $ns at 1.0 "$cbr start" $ns at 4.5 "$ftp stop" $ns at 4.5 "$cbr stop" $ns at 5.0 "finish" $ns run
