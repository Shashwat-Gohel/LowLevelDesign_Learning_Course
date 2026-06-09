# Food Delivery System — LLD Interview Guide

## Summary

This document is an interview-ready Low-Level Design (LLD) for a simplified Food Delivery System (like Swiggy/Zomato). It covers requirements, domain model, component responsibilities, key design decisions, SOLID application, and includes UML-style diagrams (using Mermaid) that you can present in an interview.

## Assumptions

- Single-city deployment (ignore cross-city routing).
- Restaurants manage their own menus and accept/reject orders.
- Delivery partners are independent workers and can accept/decline assignments.
- Payments are handled by a PaymentService abstraction (third-party gateway integration is out of scope).

## Goals

- Model a clear, extensible domain model.
- Describe runtime flows for core use-cases: Place Order, Accept Order, Assign Delivery, and Payment.
- Highlight extensibility points for features like coupons, ratings, and tracking.

---

## Requirements

Functional:

1. Browse restaurants and menus.
2. Place an order containing one or more items.
3. Restaurant accepts or rejects an order.
4. Assign a delivery partner and allow pickup + delivery updates.
5. Process payment and support multiple payment types.
6. Notify stakeholders on status changes.

Non-functional:

- Eventual consistency for order status updates.
- High availability for order placement APIs.
- Extensible payment and notification integrations.

---

## High-level Components

- API Gateway / OrderController — accepts client requests.
- OrderService — coordinates order lifecycle.
- RestaurantService — restaurant-side operations (menu, accept/reject).
- DeliveryService — delivery partner assignment and tracking.
- PaymentService — abstract payment processing.
- NotificationService — publish/subscribe for status changes.
- Repositories / DAOs — persist entities: OrderRepo, UserRepo, RestaurantRepo, DeliveryPartnerRepo.

---

## Domain Model (Entities)

Below are key entities with important attributes and methods you might discuss in an interview.

- Customer
  - id, name, phone, address
  - browseMenu(), placeOrder()

- Restaurant
  - id, name, address, menuId, status
  - updateMenu(), acceptOrder(orderId), rejectOrder(orderId)

- Menu
  - id, restaurantId, List<FoodItem>

- FoodItem
  - id, name, price, cuisine, prepTime

- Order
  - id, customerId, restaurantId, List<OrderItem>, status, totalAmount, paymentId, assignedDeliveryPartnerId
  - calculateTotal(), updateStatus(), addItem()

- OrderItem
  - id, orderId, foodItemId, quantity, price

- DeliveryPartner
  - id, name, currentLocation, isAvailable
  - acceptDelivery(orderId), updateLocation()

- Payment (abstract)
  - id, orderId, amount, currency, status
  - processPayment(), refund()
  - Implementations: `UPIPayment`, `CardPayment`, `WalletPayment`

- Notification
  - id, recipientId, channel, message, status
  - send()

---

## Class Diagram (Mermaid)

```mermaid
classDiagram
		class Customer{
			+String id
			+String name
			+browseMenu()
			+placeOrder()
		}
		class Restaurant{
			+String id
			+String name
			+updateMenu()
			+acceptOrder()
		}
		class Menu{
			+String id
			+List~FoodItem~ items
		}
		class FoodItem{
			+String id
			+String name
			+double price
		}
		class Order{
			+String id
			+OrderStatus status
			+calculateTotal()
			+updateStatus()
		}
		class OrderItem{
			+String id
			+int quantity
		}
		class DeliveryPartner{
			+String id
			+bool isAvailable
			+acceptDelivery()
		}
		class Payment{
			+String id
			+processPayment()
		}

		Customer --> Order : places
		Order --> OrderItem : contains
		Restaurant --> Menu : manages
		Menu --> FoodItem : has
		Order --> Payment : pays
		Order --> DeliveryPartner : assignedTo
```

---

## Core Sequence: Place Order (Mermaid)

```mermaid
sequenceDiagram
		participant C as Customer
		participant API as OrderController
		participant O as OrderService
		participant R as RestaurantService
		participant P as PaymentService
		participant N as NotificationService
		participant D as DeliveryService

		C->>API: POST /orders (cart)
		API->>O: createOrder(request)
		O->>R: notifyRestaurant(order)
		R-->>O: accept/reject
		alt accepted
			O->>P: processPayment(order)
			P-->>O: paymentSuccess
			O->>D: requestAssignment(order)
			D-->>O: assignedDeliveryPartner
			O->>N: publish(orderUpdated)
			O-->>API: 201 Created (orderId)
		else rejected
			O->>P: cancelIfPaid()
			O->>N: publish(orderRejected)
			O-->>API: 409 Rejected
		end
```

---

## Component Flow / Deployment Notes

- API Servers behind a load balancer, stateless.
- OrderService: stateful; use a database (Orders table) and a message bus (Kafka/RabbitMQ) for async tasks.
- PaymentService: call external gateway; keep webhook handler for async confirmations.
- NotificationService: use observer pattern; push events to channels (email/SMS/push) via adapters.

Mermaid component/flow example:

```mermaid
flowchart LR
	A[Customer] -->|HTTP| B(OrderController)
	B --> C(OrderService)
	C --> D[OrderDB]
	C -->|events| E(MessageBus)
	E --> F(DeliveryService)
	E --> G(NotificationService)
	C --> H(PaymentGateway)
```

---

## Key Design Decisions & Trade-offs

- Use an event-driven approach for non-blocking updates (order accepted -> payment processed -> delivery assigned).
- Keep `OrderService` authoritative for order lifecycle to avoid distributed state conflicts.
- Use abstractions (interfaces) for `Payment` and `Notification` to enable new providers without changing core logic (OCP, DIP).
- For strong consistency during payment and order confirmation, use local transactions or two-phase commit sparingly; prefer compensating actions and idempotent operations.

---

## Failure Scenarios & Handling

- Payment timeout: mark order `PAYMENT_PENDING` and retry asynchronously; notify customer.
- Restaurant rejection after payment: issue refund (compensating transaction) and notify customer.
- Delivery partner failure: retry assignment and escalate to nearest available partner.

---

## Extensibility Ideas

- Coupon/Promo system: apply at `OrderService` calculate phase.
- Wallet & refunds: implement as another `Payment` subclass and integrate with `PaymentService`.
- Real-time tracking: stream GPS updates from `DeliveryPartner` to a tracking microservice.

---

## Interview Tips (how to present)

- Start by clarifying assumptions and scope.
- Sketch the domain model and explain responsibilities.
- Walk through the `Place Order` sequence and explain async vs sync choices.
- Justify design patterns: where Strategy/Factory/Observer are used and why.
- Discuss trade-offs (consistency vs availability, complexity vs extensibility).

---

If you want, I can also:

- produce a simplified class skeleton in C++/Java showing interfaces and key methods,
- create additional sequence diagrams (Accept Order, Delivery lifecycle), or
- convert diagrams to PNGs for slide-ready materials.

---
