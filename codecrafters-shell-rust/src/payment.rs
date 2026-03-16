use async_std::task;
// use mysql::prelude::*;
// use mysql::*;
use mysql::params;
use sqlx::types::time::Date;
use sqlx::{Error, FromRow, MySql, MySqlPool, Pool};
use time::macros::format_description;

struct Payment {
    customer_id: i32,
    amount: i32,
    account_name: Option<String>,
}

#[derive(FromRow)]
struct Employee {
    emp_no: i32,
    birth_date: Date,
    first_name: String,
    last_name: String,
    gender: String,
    hire_date: Date,
}

pub async fn connect() -> Result<Pool<MySql>, Error> {
    MySqlPool::connect("mysql://root:password@localhost:3306/employees").await
}

pub async fn fetch_employees() {
    let pool = connect().await.unwrap();
    let employees: Vec<Employee> =
        sqlx::query_as::<_, Employee>("SELECT * FROM employees WHERE emp_no <= 10010")
            .fetch_all(&pool)
            .await
            .unwrap();

    let format = format_description!("[day]/[month]/[year]");
    for employee in employees {
        println!(
            "No.: {}, Birth Date: {}, First Name: {}, Last Name: {}, Gender: {}, Hire Date: {}",
            employee.emp_no,
            employee.birth_date.format(&format).unwrap(),
            employee.first_name,
            employee.last_name,
            employee.gender,
            employee.hire_date.format(&format).unwrap()
        );
    }
}

pub fn mainx() {
    let payments = vec![
        Payment {
            customer_id: 1,
            amount: 2,
            account_name: None,
        },
        Payment {
            customer_id: 2,
            amount: 3,
            account_name: Some("foo".into()),
        },
        Payment {
            customer_id: 2,
            amount: 3,
            account_name: None,
        },
        Payment {
            customer_id: 2,
            amount: 3,
            account_name: None,
        },
        Payment {
            customer_id: 2,
            amount: 3,
            account_name: Some("bar".into()),
        },
    ];

    payments.iter().map(|p| {
        params! {
            "customer_id" => p.customer_id,
            "amount" => p.amount,
            "account_name" => &p.account_name
        }
    });

    task::block_on(fetch_employees());
}
