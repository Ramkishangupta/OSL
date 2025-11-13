g++ scan.cpp -o disk
./disk

(example input)

Enter total number of cylinders: 200
Enter number of disk requests: 9
Enter disk requests:
27 129 110 186 147 41 10 64 120
Enter initial head position: 63

(output formal esa dikhega kuch similar sa)
SSTF Order: 63 -> 64 -> 41 -> 27 -> 10 -> 110 -> 120 -> ...
Total Head Movement (SSTF) = XXX

SCAN Order: 63 -> 64 -> 110 -> 120 -> 129 -> ...
Total Head Movement (SCAN) = XXX

C-LOOK Order: 63 -> 64 -> 110 -> 120 -> ...
Total Head Movement (C-LOOK) = XXX



 Queue: 27, 129, 110, 186, 147, 41, 10, 64, 120
 Head starts at 63
 Total cylinders ≈ 0–199
 Direction = away from spindle → means towards higher cylinders



 SSTF (Shortest Seek Time First) Explanation

 SSTF Order: 63 -> 64 -> 41 -> 27 -> 10 -> 110 -> 120 -> 129 -> 147 -> 186
(cause start 63 se h) : SSTF selects the closest request to the current head.

Closest request from 63 is 64 ( diff 1 h ) to head 64 ho gya 
Closest request from 64 is 41 (diff dekh sabka ) to head 41 ho gya 



SCAN (Elevator Algorithm) Explanation

Direction = away from spindle = towards higher cylinders (UP) (pehle upar jayega)

to 63 head tha usse upar wali saari request lega :- 
64
110
120
129
147
186 then end pe jayega 199

ab direction reverse karega to less than 63 wale:
41
27
10

to scan order hua: 63 -> 64 -> 110 -> 120 -> 129 -> 147 -> 186 -> 199 -> 41 -> 27 -> 10




C-LOOK (Circular LOOK) Explanation

Moves only in one direction (UP)
Stops at highest request
Jumps directly to lowest request (circular movement)
Does NOT go to the physical end (199)

to head is 63 : 63 se upar wale saare 

64

110

120

129

147

186


ab 186 se baad 1st(lowest) pe cause circular motion
10

27

41 (dekh direction up hi h)

scan order :- 63 -> 64 -> 110 -> 120 -> 129 -> 147 -> 186 -> (jump) -> 10 -> 27 -> 41
