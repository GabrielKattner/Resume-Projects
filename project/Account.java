/**project this is the name of my package file
 * 
 */
package project;

import java.util.Scanner;

/**Account guidelines that initializes ID, Name and Balance
 * 
 */

public class Account {
	//part 1: Attributes
	private String ID;//These three variables are called Instance Variables
	private String name;
	private double balance;
	
	//part 2: Constructors 
	
	/** Account what the Account object needs to be created
	 * 
	 * @param id The users ID that is unique to each account
	 * @param n The users name that is unique to each account
	 * @param b The users balance that is unique to each account
	 */
	
	public Account(String id, String n, double b) {
		this.ID = id;
		this.name = n;
		this.balance = b;
	}
	
	/**Account this is another possible way of creating the object, but it doesn't require the user to input a balance in case the user doesn't want to deposit funds
	 * 
	 * @param id The users ID that is unique to each account
	 * @param n The users name that is unique to each account
	 */
	
	public Account(String id, String n) {
		this(id,n,0);
	}
	
	//part 3: Methods
	//get balance
	
	/**getBalance returns the given Accounts balance
	 * 
	 * @return this Accounts balance
	 */
	
	public double getBalance() {
		return this.balance;
	}
	
	/**getID returns the given Accounts ID
	 * 
	 * @return this Accounts ID
	 */
	
	public String getID() {
		return this.ID;
	}
	
	/**getName returns this given Accounts name
	 * 
	 * @return this Accounts name
	 */
	
	public String getName() {
		return this.name;
	}
	
	/**deposit takes the given double and adds it to the Accounts balance
	 * 
	 * @param income the money being deposited into the Account
	 * @return the Accounts newly modified balance
	 */
	
	public double deposit(double income) {
		balance += income;
		return this.balance;
	}
	
	/**transfer subtracts the desired amount of money from the base Account and then moves that money to another Account 
	 * 
	 * @param transferAmount the amount of money that wants to be transfered
	 * @param another the account the money is being moved to
	 * @return true if the base Account has enough funds, false if it doesn't
	 */
	
	public boolean transfer(double transferAmount, Account another) {
		if(balance < transferAmount) {
			return false;
		}else {
			balance -= transferAmount;
			another.deposit(transferAmount);
			return true;
		}
		
	}
	
	/**withdraw checks if an Account has a desired amount of money, if it does then those funds are removed from the Account
	 * 
	 * @param wantAmount the amount that is going to be taken out
	 * @return true if the Account has enough money, false if it doesn't
	 */
	
	public boolean withdraw(double wantAmount) {
		if(balance < wantAmount) {
			return false;
		}else {
			balance -= wantAmount;
			return true;
		}
	}
	
	
}
