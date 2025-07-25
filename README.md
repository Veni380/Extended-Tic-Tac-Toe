Extended Tic-Tac-Toe

You play on a square board, sizes 3-10.
You can choose the winning sequence length.
X goes first, O goes second.

You can select players in main() in tictactoe.cpp.
Currently set: Human plays X, mini-max plays O
Available options is a human player, a random mover, and a mini-max bot.

You can choose the time limit for mini-max (ms) in object parameter.
If you leave it empty, the default of 100 ms is used.

Note that the algorithm always completes its search for each depth it starts.
It estimates how much time the next depth will take and tries to stay within the limit but overshoots sometimes.

You can adjust how much the algorithm favors longer sequences in players.cpp lines 227-239.
With unlimited compute a high number like 10 is optimal but with limited compute lower factors are favorable.

Simply use <make> with no additinoal arguments to compile.