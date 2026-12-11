ns prog2.tcl
#File : prog2.tcl
        set ns[new Simulator] set nf[open prog2.nam w] $ns namtrace -
    all $nf
        set tf[open prog2.tr w] $ns trace -
    all $tf
        proc finish{}
{
    global ns nf tf
            $ns flush -
        trace
            close $nf
                close $tf
                    set drops[exec awk { $1 == "d" && $5 == "ping" {count++} END{print count + 0} } prog2.tr] puts "The number of ping packets dropped are $drops" if { [info exists::env(DISPLAY)] }
    {
        if
        {
            [catch {exec nam prog2.nam & } err]
        } {
            puts "Optional viewer unavailable: $err"
        }
    }
    exit 0
}
for
{
    set i 0
}
{$i < 6} {
    incr i
}
{
    set n($i)[$ns node]
}
for
{
    set i 0
}
{$i < 5} {
    incr i
}
{
    $ns duplex - link $n($i) $n([expr $i + 1]) 1Mb 10ms DropTail $ns queue - limit $n($i) $n([expr $i + 1]) 2 $ns queue - limit $n([expr $i + 1]) $n($i) 2}
#Ping agents
        Agent /
        Ping instproc recv{from rtt} {
            puts "Ping reply from node $from: $rtt ms"} set ping0[new Agent / Ping] $ns attach -
    agent $n(0) $ping0
    set ping5[new Agent / Ping] $ns attach
    - agent $n(5) $ping5 $ns connect $ping0 $ping5
#TCP / CBR congestion traffic
    set tcp[new Agent / TCP] $ns attach
    - agent $n(0) $tcp set sink[new Agent / TCPSink] $ns attach - agent $n(5) $sink $ns connect $tcp $sink set ftp[new Application / FTP] $ftp attach - agent $tcp set udp[new Agent / UDP] $ns attach - agent $n(0) $udp set null[new Agent / Null] $ns attach - agent $n(5) $null $ns connect $udp $null set cbr[new Application / Traffic / CBR] $cbr set packetSize_ 500 $cbr set rate_ 1Mb $cbr set random_ 0 $cbr attach - agent $udp $ns at 0.2 "$ping0 send" $ns at 0.4 "$ping0 send" $ns at 0.6 "$ping5 send" $ns at 0.8 "$ftp start" $ns at 1.0 "$cbr start" $ns at 1.2 "$ping0 send" $ns at 1.4 "$ping5 send" $ns at 1.6 "$ftp stop" $ns at 1.6 "$cbr stop" $ns at 2.0 "finish" $ns run
