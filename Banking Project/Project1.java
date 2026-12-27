package project;

import java.util.*;

public class Project1 {
	
	public static final int MAX = 100; //class variable meaning its shared throughout the entire class
	public static Scanner input = new Scanner(System.in); //imported so user inputs can be done
	
	public static void main(String[] args) {
		Account[] allUsers = new Account[MAX]; //array of Accounts
		int currentSize = 0; //marks how much of the array has been used
		String mainMenuOption = "0"; //marker for whether the user wants to make a new account or already has one
		String whileRunner = "1"; //holder for the while loop
		
		//while whileRunner is set to 1 it will continuously run
		
		while(whileRunner.equals("1")) {
			
			displayMainMenu();
			
			mainMenuOption = input.next();
			
			if(mainMenuOption.equals("1")) {
				//new user
				if(currentSize == MAX) {
					System.out.println("Invalid Input\n");
				}else {
					createNewUser(currentSize, allUsers);
					currentSize++;
				}
			}else if(mainMenuOption.equals("2") && currentSize != 0) {
				//current user
				currentUser(currentSize, allUsers);
			}else {
				System.out.println("\nSorry but You're Our First Customer so we Recommend You Make An Account...\n");
			}
			
			logoutMenu();
			
			whileRunner = input.next();
			
		}
		System.out.println("");
		System.out.println("");
		System.out.println("");
		System.out.println("Have a Good Day! :D");
		
	}
	public static void displayMainMenu() {
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("|                                                             |");
		System.out.println("|                                                             |");
		System.out.println("|             Welcome to Bank of Banker Bank.                 |");
		System.out.println("|                                                             |");
		System.out.println("|                                                             |");
		System.out.println("|        Please Select from the menu options below            |");
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("|1. Create an Account                                         |");
		System.out.println("|2. Log Into an Existing Account                              |");
		System.out.println("x-------------------------------------------------------------x");
		System.out.print("Enter: ");
	}
	
	public static void displayCurrentUserMenu() {
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("|                                                             |");
		System.out.println("|                                                             |");
		System.out.println("|  Thank you for being an associate of Bank of Banker Bank!   |");
		System.out.println("|                                                             |");
		System.out.println("|                                                             |");
		System.out.println("|        Please Select from the menu options below            |");
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("|1. Deposit                                                   |");
		System.out.println("|2. Withdraw                                                  |");
		System.out.println("|3. Account Balance                                           |");
		System.out.println("|4. Money Transfer                                            |");
		System.out.println("x-------------------------------------------------------------x");
		System.out.print("Enter: ");
	}
	
	public static void createNewUser(int currentsize, Account[] all) {
		if(currentsize < MAX) {
			
			System.out.print("Please enter your ID: ");
			String ID = input.next();
			System.out.print("\n");
			
			System.out.print("Please enter your Name: ");
			String Name = input.next();
			System.out.println();
			
			System.out.print("Would you like to make your first deposit? Enter Y for yes: ");
			String depositCheck = input.next();
			
			for(int g = 0; g < currentsize; g++) {
			    if(all[g].getID().equals(ID)) {
			        System.out.println("This ID is Taken. Please Enter a New One");
			        System.out.print("Enter: ");
			        ID = input.next();
			        g = -1; // restart the search
			    }
			}
			
			if(depositCheck.equals("Y") || depositCheck.equals("y")) {
				System.out.print("Please Enter your deposit: ");
				Double Deposit = input.nextDouble();
				
				
				for(int i = 0; i < MAX; i++) {
					if(all[i] == (null)) {
						all[i] = new Account(ID, Name, Deposit);
						break;
					}
				}
			}else {
				for(int i = 0; i < MAX; i++) {
					if(all[i] == (null)) {
						all[i] = new Account(ID, Name);
						break;
					}
				}
			}
			
		}
	}
	
	public static void currentUser(int currentSize, Account [] all) {
		
		System.out.print("Please Enter Your ID: ");
		
		String ID = input.next();
		
		for(int z = 0; z < currentSize; z++) {
			if(all[z].getID().equals(ID)) {
				
				String menuOptionHolder = "1";
				
				while(!menuOptionHolder.equals("5")) {
					
					if(menuOptionHolder.equals("1")) {
						displayCurrentUserMenu();
						menuOptionHolder = "0";
					}
					
					String currentUserChoice = input.next();
					
					
					//Deposit
					if(currentUserChoice.equals("1")) {
						System.out.print("Please Enter The Amount You Wish to Deposit: ");
						double userDepositInput = input.nextDouble();
						System.out.print("\n");
						
						all[z].deposit(userDepositInput);
						
						logoutMenu();
						
						menuOptionHolder = input.next();
						
					}
					//Withdraw
					else if(currentUserChoice.equals("2")) {
						System.out.print("Please Enter How Much You Would Like to Withdraw: ");
						double userWithdrawInput = input.nextDouble();
						System.out.print("\n");
						
						all[z].withdraw(userWithdrawInput);
						
						logoutMenu();
						
						menuOptionHolder = input.next();
						
					}
					//Account balance
					else if(currentUserChoice.equals("3")) {
						System.out.println("Your balance is :$ " + all[z].getBalance());
						System.out.print("\n");
						
						logoutMenu();
						
						menuOptionHolder = input.next();
						
					}
					//Transfer Funds
					else if(currentUserChoice.equals("4")) {
						
						double userTransferAmount = 0;
						
						for(int x = 0; x < currentSize; x++) {
							System.out.println("Index: " + x);
							System.out.println("Name: " + all[x].getName());
						}
						
						System.out.println("Please Enter the Index of the User Whom to Make a Transfer to: ");
						int userTransferTarget = input.nextInt();
						
						for(int y = 0; y < currentSize; y++) {
							if(userTransferTarget == z) {
								
								System.out.println("You can not transfer money to yourself..");
							}else if(userTransferTarget >= 0 && userTransferTarget < currentSize) {
								System.out.print("Please Enter the Amount you Would Like to Transfer: ");
								userTransferAmount = input.nextDouble();
								System.out.println("");
								
								if(all[z].transfer(userTransferAmount, all[userTransferTarget])) {
									System.out.println("Transfer Successful!!");
								}else {
									System.out.println("Not Enough Funds..");
								}
							
							}
							
														
						}

						
					}else {
						System.out.println("Please input a valid input");
				}
					
					logoutMenu();
					
					menuOptionHolder = input.next();
					
				}
			
			}else if(z == currentSize-1 && !all[z].getID().equals(ID)) {
				System.out.println("We're sorry but this ID was Invalid");
			}
		}
		
	}
	
	public static void logoutMenu() {
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("|1. Display Menu                                              |");
		System.out.println("|5. Log out                                                   |");
		System.out.println("x-------------------------------------------------------------x");
		System.out.println("");
		System.out.print("Enter: ");
	}
	
}
