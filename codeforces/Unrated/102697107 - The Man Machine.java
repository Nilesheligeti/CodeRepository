
import java.util.*;

public class Main {

    static int count = 0;

    static boolean[] col;
    static boolean[] diag1;
    static boolean[] diag2;

    static void solve(int row, int n) {

        if (row == n) {
            count++;
            return;
        }

        for (int c = 0; c < n; c++) {

            int d1 = row - c + n - 1;
            int d2 = row + c;

            if (!col[c] && !diag1[d1] && !diag2[d2]) {

                col[c] = true;
                diag1[d1] = true;
                diag2[d2] = true;

                solve(row + 1, n);

                // Backtracking
                col[c] = false;
                diag1[d1] = false;
                diag2[d2] = false;
            }
        }
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();

        col = new boolean[n];
        diag1 = new boolean[2 * n - 1];
        diag2 = new boolean[2 * n - 1];

        solve(0, n);

        System.out.println(count);
    }
}
