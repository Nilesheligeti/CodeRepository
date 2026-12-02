
import java.util.*;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int k = sc.nextInt();

        PriorityQueue<Integer> pq =
            new PriorityQueue<>(Collections.reverseOrder());

        
        for (int i = 0; i <= 30; i++) {
            if ((n & (1 << i)) != 0) {
                pq.add(1 << i);
            }
        }

        if (pq.size() > k || n < k) {
            System.out.println("NO");
            return;
        }

        
        while (pq.size() < k) {
            int x = pq.poll();

            if (x == 1) {
                System.out.println("NO");
                return;
            }

            pq.add(x / 2);
            pq.add(x / 2);
        }

        System.out.println("YES");

        while (!pq.isEmpty()) {
            System.out.print(pq.poll() + " ");
        }
    }
}
